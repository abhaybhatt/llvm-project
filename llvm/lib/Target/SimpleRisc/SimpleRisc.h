//===-- SimpleRisc.h - Top-level interface for SimpleRisc ------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This file contains the entry points for global functions defined in the LLVM
// SimpleRisc back-end.
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_SIMPLERISC_SIMPLERISC_H
#define LLVM_LIB_TARGET_SIMPLERISC_SIMPLERISC_H

#include "MCTargetDesc/SimpleRiscMCTargetDesc.h"
#include "llvm/Pass.h"
#include "llvm/Target/TargetMachine.h"

namespace llvm {
class SimpleRiscTargetMachine;
class AsmPrinter;
class FunctionPass;
class MCInst;
class MachineInstr;
class PassRegistry;

// Instruction selection pass
FunctionPass *createSimpleRiscISelDag(SimpleRiscTargetMachine &TM,
                                      CodeGenOptLevel OptLevel);

void initializeSimpleRiscDAGToDAGISelPass(PassRegistry &);

void LowerSimpleRiscMachineInstrToMCInst(const MachineInstr *MI, MCInst &OutMI,
                                         AsmPrinter &AP);

} // end namespace llvm

#endif // LLVM_LIB_TARGET_SIMPLERISC_SIMPLERISC_H
