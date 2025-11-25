//===-- SimpleRiscRegisterInfo.cpp - SimpleRisc Register Information -----===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This file contains the SimpleRisc implementation of the TargetRegisterInfo class.
//
//===----------------------------------------------------------------------===//

#include "SimpleRiscRegisterInfo.h"
#include "SimpleRisc.h"
#include "SimpleRiscSubtarget.h"
#include "llvm/CodeGen/MachineFrameInfo.h"
#include "llvm/CodeGen/MachineFunction.h"
#include "llvm/CodeGen/MachineInstrBuilder.h"
#include "llvm/CodeGen/RegisterScavenging.h"
#include "llvm/CodeGen/TargetFrameLowering.h"
#include "llvm/CodeGen/TargetInstrInfo.h"
#include "llvm/Support/Debug.h"
#include "llvm/Support/ErrorHandling.h"

using namespace llvm;

#define DEBUG_TYPE "simplerisc-reginfo"

#define GET_REGINFO_TARGET_DESC
#include "SimpleRiscGenRegisterInfo.inc"

SimpleRiscRegisterInfo::SimpleRiscRegisterInfo()
    : SimpleRiscGenRegisterInfo(SimpleRisc::R15) {}

const MCPhysReg *
SimpleRiscRegisterInfo::getCalleeSavedRegs(const MachineFunction *MF) const {
  // Return the callee-saved registers defined in SimpleRiscCallingConv.td
  return CSR_SimpleRisc_SaveList;
}

BitVector SimpleRiscRegisterInfo::getReservedRegs(const MachineFunction &MF) const {
  BitVector Reserved(getNumRegs());

  // Mark SP (R14) as reserved - it's the stack pointer
  Reserved.set(SimpleRisc::R14);
  
  // Mark RA (R15) as reserved - it's the return address register
  Reserved.set(SimpleRisc::R15);

  // Mark FLAGS as reserved - it's an internal register
  Reserved.set(SimpleRisc::FLAGS);

  return Reserved;
}

bool SimpleRiscRegisterInfo::eliminateFrameIndex(MachineBasicBlock::iterator II,
                                                 int SPAdj, unsigned FIOperandNum,
                                                 RegScavenger *RS) const {
  MachineInstr &MI = *II;
  MachineFunction &MF = *MI.getParent()->getParent();
  MachineFrameInfo &MFI = MF.getFrameInfo();
  const TargetFrameLowering *TFI = MF.getSubtarget().getFrameLowering();

  // Get the frame index from the operand
  int FrameIndex = MI.getOperand(FIOperandNum).getIndex();

  // Calculate the offset from the stack pointer
  // This includes:
  // 1. The object's offset in the frame
  // 2. The stack size
  // 3. Any adjustments from the frame lowering
  int64_t Offset = MFI.getObjectOffset(FrameIndex);
  
  // Add the stack size to get offset from current SP
  uint64_t StackSize = MFI.getStackSize();
  Offset += StackSize;

  // Get the base register (should be SP)
  Register BaseReg = getFrameRegister(MF);

  // Replace FrameIndex operand with immediate offset
  MI.getOperand(FIOperandNum).ChangeToRegister(BaseReg, false);
  
  // The next operand should be the immediate offset
  // For LD/ST instructions: ld rd, [rs1, imm] or st rd, [rs1, imm]
  // We need to update the immediate operand
  if (FIOperandNum + 1 < MI.getNumOperands()) {
    MachineOperand &ImmOp = MI.getOperand(FIOperandNum + 1);
    if (ImmOp.isImm()) {
      int64_t NewOffset = Offset + ImmOp.getImm();
      
      // Check if offset fits in 16-bit signed immediate
      if (!isInt<16>(NewOffset)) {
        // TODO: For large offsets, we need to materialize the offset
        // in a temporary register. For now, report an error.
        report_fatal_error("Frame index offset too large for immediate field");
      }
      
      ImmOp.setImm(NewOffset);
    }
  }

  return false;
}

Register SimpleRiscRegisterInfo::getFrameRegister(const MachineFunction &MF) const {
  // We use SP (R14) as the frame register
  // TODO: Add frame pointer support if needed
  return SimpleRisc::R14;
}
