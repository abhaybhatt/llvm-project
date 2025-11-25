//===-- SimpleRiscFrameLowering.cpp - SimpleRisc Frame Lowering ----------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This file contains the SimpleRisc implementation of TargetFrameLowering class.
//
//===----------------------------------------------------------------------===//

#include "SimpleRiscFrameLowering.h"
#include "SimpleRisc.h"
#include "SimpleRiscInstrInfo.h"
#include "SimpleRiscSubtarget.h"
#include "llvm/CodeGen/MachineFrameInfo.h"
#include "llvm/CodeGen/MachineFunction.h"
#include "llvm/CodeGen/MachineInstrBuilder.h"
#include "llvm/CodeGen/MachineRegisterInfo.h"
#include "llvm/CodeGen/RegisterScavenging.h"
#include "llvm/IR/Function.h"
#include "llvm/Support/Debug.h"

using namespace llvm;

#define DEBUG_TYPE "simplerisc-framelowering"

SimpleRiscFrameLowering::SimpleRiscFrameLowering(const SimpleRiscSubtarget &STI)
    : TargetFrameLowering(StackGrowsDown,
                          /*StackAlignment=*/Align(4),
                          /*LocalAreaOffset=*/0) {}

bool SimpleRiscFrameLowering::hasFPImpl(const MachineFunction &MF) const {
  // For now, we don't use a frame pointer
  // We use SP for all frame references
  return false;
}

void SimpleRiscFrameLowering::determineCalleeSaves(MachineFunction &MF,
                                                   BitVector &SavedRegs,
                                                   RegScavenger *RS) const {
  TargetFrameLowering::determineCalleeSaves(MF, SavedRegs, RS);

  // Always save RA (return address) if this function has calls
  if (MF.getFrameInfo().hasCalls()) {
    SavedRegs.set(SimpleRisc::R15);
  }
}

void SimpleRiscFrameLowering::emitPrologue(MachineFunction &MF,
                                           MachineBasicBlock &MBB) const {
  MachineFrameInfo &MFI = MF.getFrameInfo();
  const SimpleRiscInstrInfo *TII =
      MF.getSubtarget<SimpleRiscSubtarget>().getInstrInfo();
  MachineBasicBlock::iterator MBBI = MBB.begin();
  DebugLoc DL = MBBI != MBB.end() ? MBBI->getDebugLoc() : DebugLoc();

  // Calculate stack size
  uint64_t StackSize = MFI.getStackSize();

  // Early exit if no stack allocation needed
  if (StackSize == 0 && !MFI.adjustsStack())
    return;

  // Adjust stack size to be 4-byte aligned
  StackSize = alignTo(StackSize, getStackAlign());
  MFI.setStackSize(StackSize);

  // Get the list of callee-saved registers
  const std::vector<CalleeSavedInfo> &CSI = MFI.getCalleeSavedInfo();

  // Save callee-saved registers
  for (const CalleeSavedInfo &CS : CSI) {
    Register Reg = CS.getReg();
    int FI = CS.getFrameIdx();
    
    // Get the offset for this frame index
    int64_t Offset = MFI.getObjectOffset(FI);
    
    // Emit: st Reg, [R14, Offset]
    BuildMI(MBB, MBBI, DL, TII->get(SimpleRisc::ST))
        .addReg(Reg, RegState::Kill)
        .addReg(SimpleRisc::R14)
        .addImm(Offset)
        .setMIFlag(MachineInstr::FrameSetup);
  }

  // Allocate stack space by adjusting R14
  // Emit: add R14, R14, -StackSize
  if (StackSize != 0) {
    // Check if immediate fits in 16 bits
    if (isInt<16>(-StackSize)) {
      BuildMI(MBB, MBBI, DL, TII->get(SimpleRisc::ADDi), SimpleRisc::R14)
          .addReg(SimpleRisc::R14)
          .addImm(-StackSize)
          .setMIFlag(MachineInstr::FrameSetup);
    } else {
      // For large stack sizes, we'd need to materialize the constant
      // For now, report an error
      report_fatal_error("Stack size too large for immediate field");
    }
  }
}

void SimpleRiscFrameLowering::emitEpilogue(MachineFunction &MF,
                                           MachineBasicBlock &MBB) const {
  MachineFrameInfo &MFI = MF.getFrameInfo();
  const SimpleRiscInstrInfo *TII =
      MF.getSubtarget<SimpleRiscSubtarget>().getInstrInfo();
  MachineBasicBlock::iterator MBBI = MBB.getLastNonDebugInstr();
  DebugLoc DL = MBBI->getDebugLoc();

  // Calculate stack size
  uint64_t StackSize = MFI.getStackSize();

  // Deallocate stack space by adjusting R14
  // Emit: add R14, R14, StackSize
  if (StackSize != 0) {
    if (isInt<16>(StackSize)) {
      BuildMI(MBB, MBBI, DL, TII->get(SimpleRisc::ADDi), SimpleRisc::R14)
          .addReg(SimpleRisc::R14)
          .addImm(StackSize)
          .setMIFlag(MachineInstr::FrameDestroy);
    } else {
      report_fatal_error("Stack size too large for immediate field");
    }
  }

  // Restore callee-saved registers
  const std::vector<CalleeSavedInfo> &CSI = MFI.getCalleeSavedInfo();
  
  // Restore in reverse order
  for (auto I = CSI.rbegin(), E = CSI.rend(); I != E; ++I) {
    Register Reg = I->getReg();
    int FI = I->getFrameIdx();
    
    // Get the offset for this frame index
    int64_t Offset = MFI.getObjectOffset(FI);
    
    // Emit: ld Reg, [R14, Offset]
    BuildMI(MBB, MBBI, DL, TII->get(SimpleRisc::LD), Reg)
        .addReg(SimpleRisc::R14)
        .addImm(Offset + StackSize)  // Adjust for deallocated stack
        .setMIFlag(MachineInstr::FrameDestroy);
  }
}

MachineBasicBlock::iterator SimpleRiscFrameLowering::eliminateCallFramePseudoInstr(
    MachineFunction &MF, MachineBasicBlock &MBB,
    MachineBasicBlock::iterator MI) const {
  // We don't have ADJCALLSTACKDOWN/UP pseudos yet
  // When we add them, this function will handle them
  // For now, just remove the instruction
  return MBB.erase(MI);
}

StackOffset SimpleRiscFrameLowering::getFrameIndexReference(
    const MachineFunction &MF, int FI, Register &FrameReg) const {
  const MachineFrameInfo &MFI = MF.getFrameInfo();
  
  // We use R14 as the frame register
  FrameReg = SimpleRisc::R14;
  
  // Calculate offset from R14
  int64_t Offset = MFI.getObjectOffset(FI);
  uint64_t StackSize = MFI.getStackSize();
  
  // Offset from current R14 = object offset + stack size
  return StackOffset::getFixed(Offset + StackSize);
}
