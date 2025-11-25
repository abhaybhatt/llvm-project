//===-- SimpleRiscInstrInfo.cpp - SimpleRisc Instruction Information -----===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This file contains the SimpleRisc implementation of the TargetInstrInfo class.
//
//===----------------------------------------------------------------------===//

#include "SimpleRiscInstrInfo.h"
#include "SimpleRisc.h"
#include "SimpleRiscSubtarget.h"
#include "llvm/CodeGen/MachineFrameInfo.h"
#include "llvm/CodeGen/MachineInstrBuilder.h"
#include "llvm/CodeGen/MachineRegisterInfo.h"
#include "llvm/Support/Debug.h"
#include "llvm/Support/ErrorHandling.h"

using namespace llvm;

#define DEBUG_TYPE "simplerisc-instrinfo"

#define GET_INSTRINFO_CTOR_DTOR
#include "SimpleRiscGenInstrInfo.inc"

SimpleRiscInstrInfo::SimpleRiscInstrInfo(const SimpleRiscSubtarget &STI)
    : SimpleRiscGenInstrInfo(STI, 0, 0, 0, 0), RI() {}

void SimpleRiscInstrInfo::copyPhysReg(MachineBasicBlock &MBB,
                                      MachineBasicBlock::iterator MI,
                                      const DebugLoc &DL, Register DestReg,
                                      Register SrcReg, bool KillSrc,
                                      bool RenamableDest, bool RenamableSrc) const {
  // Emit: mov DestReg, SrcReg
  BuildMI(MBB, MI, DL, get(SimpleRisc::MOV), DestReg)
      .addReg(SrcReg, getKillRegState(KillSrc));
}

void SimpleRiscInstrInfo::storeRegToStackSlot(
    MachineBasicBlock &MBB, MachineBasicBlock::iterator MI, Register SrcReg,
    bool isKill, int FrameIndex, const TargetRegisterClass *RC,
    const TargetRegisterInfo *TRI, Register VReg,
    MachineInstr::MIFlag Flags) const {
  DebugLoc DL;
  if (MI != MBB.end())
    DL = MI->getDebugLoc();

  // Emit: st SrcReg, [SP, FrameIndex]
  BuildMI(MBB, MI, DL, get(SimpleRisc::ST))
      .addReg(SrcReg, getKillRegState(isKill))
      .addReg(SimpleRisc::R14)
      .addFrameIndex(FrameIndex)
      .addImm(0);
}

void SimpleRiscInstrInfo::loadRegFromStackSlot(
    MachineBasicBlock &MBB, MachineBasicBlock::iterator MI, Register DestReg,
    int FrameIndex, const TargetRegisterClass *RC,
    const TargetRegisterInfo *TRI, Register VReg,
    MachineInstr::MIFlag Flags) const {
  DebugLoc DL;
  if (MI != MBB.end())
    DL = MI->getDebugLoc();

  // Emit: ld DestReg, [SP, FrameIndex]
  BuildMI(MBB, MI, DL, get(SimpleRisc::LD), DestReg)
      .addReg(SimpleRisc::R14)
      .addFrameIndex(FrameIndex)
      .addImm(0);
}

bool SimpleRiscInstrInfo::analyzeBranch(MachineBasicBlock &MBB,
                                        MachineBasicBlock *&TBB,
                                        MachineBasicBlock *&FBB,
                                        SmallVectorImpl<MachineOperand> &Cond,
                                        bool AllowModify) const {
  // Start from the bottom of the block and work up, examining the
  // terminator instructions.
  MachineBasicBlock::iterator I = MBB.end();
  while (I != MBB.begin()) {
    --I;
    if (I->isDebugInstr())
      continue;

    // Working from the bottom, when we see a non-terminator instruction, we're
    // done.
    if (!isUnpredicatedTerminator(*I))
      break;

    // A terminator that isn't a branch can't easily be handled by this
    // analysis.
    if (!I->isBranch())
      return true;

    // Handle unconditional branches.
    if (I->getOpcode() == SimpleRisc::B) {
      TBB = I->getOperand(0).getMBB();
      continue;
    }

    // Handle conditional branches (BEQ, BGT)
    unsigned Opc = I->getOpcode();
    if (Opc == SimpleRisc::BEQ || Opc == SimpleRisc::BGT) {
      // If this is not the first branch in the block, we can't handle it.
      if (!Cond.empty())
        return true;

      // Get the branch target
      TBB = I->getOperand(0).getMBB();
      
      // Store the condition (opcode represents the condition)
      Cond.push_back(MachineOperand::CreateImm(Opc));
      continue;
    }

    // Can't handle other instructions.
    return true;
  }

  return false;
}

unsigned SimpleRiscInstrInfo::removeBranch(MachineBasicBlock &MBB,
                                           int *BytesRemoved) const {
  MachineBasicBlock::iterator I = MBB.end();
  unsigned Count = 0;
  unsigned RemovedSize = 0;

  while (I != MBB.begin()) {
    --I;
    if (I->isDebugInstr())
      continue;
    if (I->getOpcode() != SimpleRisc::B && I->getOpcode() != SimpleRisc::BEQ &&
        I->getOpcode() != SimpleRisc::BGT)
      break;
    // Remove the branch.
    RemovedSize += getInstSizeInBytes(*I);
    I->eraseFromParent();
    I = MBB.end();
    ++Count;
  }

  if (BytesRemoved)
    *BytesRemoved = RemovedSize;

  return Count;
}

unsigned SimpleRiscInstrInfo::insertBranch(
    MachineBasicBlock &MBB, MachineBasicBlock *TBB, MachineBasicBlock *FBB,
    ArrayRef<MachineOperand> Cond, const DebugLoc &DL, int *BytesAdded) const {
  unsigned Count = 0;
  unsigned InsertedSize = 0;

  // Shouldn't be a fall through.
  assert(TBB && "insertBranch must not be told to insert a fallthrough");

  if (Cond.empty()) {
    // Unconditional branch
    BuildMI(&MBB, DL, get(SimpleRisc::B)).addMBB(TBB);
    Count++;
    InsertedSize += 4;
  } else {
    // Conditional branch
    unsigned Opc = Cond[0].getImm();
    BuildMI(&MBB, DL, get(Opc)).addMBB(TBB);
    Count++;
    InsertedSize += 4;

    // If there's a false branch, insert unconditional branch to it
    if (FBB) {
      BuildMI(&MBB, DL, get(SimpleRisc::B)).addMBB(FBB);
      Count++;
      InsertedSize += 4;
    }
  }

  if (BytesAdded)
    *BytesAdded = InsertedSize;

  return Count;
}

unsigned SimpleRiscInstrInfo::getInstSizeInBytes(const MachineInstr &MI) const {
  // All SimpleRisc instructions are 32-bit (4 bytes)
  return 4;
}
