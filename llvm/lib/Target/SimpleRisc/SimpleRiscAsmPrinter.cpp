//===-- SimpleRiscAsmPrinter.cpp - SimpleRisc LLVM Assembly Printer ------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This file contains a printer that converts from our internal representation
// of machine-dependent LLVM code to SimpleRisc assembly language.
//
//===----------------------------------------------------------------------===//

#include "SimpleRisc.h"
#include "TargetInfo/SimpleRiscTargetInfo.h"
#include "llvm/CodeGen/AsmPrinter.h"
#include "llvm/MC/MCStreamer.h"
#include "llvm/MC/TargetRegistry.h"

using namespace llvm;

namespace {
class SimpleRiscAsmPrinter : public AsmPrinter {
public:
  explicit SimpleRiscAsmPrinter(TargetMachine &TM,
                                std::unique_ptr<MCStreamer> Streamer)
      : AsmPrinter(TM, std::move(Streamer)) {}

  StringRef getPassName() const override { return "SimpleRisc Assembly Printer"; }

  void emitInstruction(const MachineInstr *MI) override;
};
} // end anonymous namespace

void SimpleRiscAsmPrinter::emitInstruction(const MachineInstr *MI) {
  // Lower to MCInst and emit
  MCInst TmpInst;
  LowerSimpleRiscMachineInstrToMCInst(MI, TmpInst, *this);
  EmitToStreamer(*OutStreamer, TmpInst);
}

// Force static initialization.
extern "C" LLVM_EXTERNAL_VISIBILITY void LLVMInitializeSimpleRiscAsmPrinter() {
  RegisterAsmPrinter<SimpleRiscAsmPrinter> X(getTheSimpleRisc32Target());
}
