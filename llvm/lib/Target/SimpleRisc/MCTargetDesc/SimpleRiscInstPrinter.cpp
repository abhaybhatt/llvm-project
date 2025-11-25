//===-- SimpleRiscInstPrinter.cpp - Convert SimpleRisc MCInst to asm -----===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This class prints a SimpleRisc MCInst to a .s file.
//
//===----------------------------------------------------------------------===//

#include "SimpleRiscInstPrinter.h"
#include "llvm/MC/MCAsmInfo.h"
#include "llvm/MC/MCExpr.h"
#include "llvm/MC/MCInst.h"
#include "llvm/MC/MCSymbol.h"
#include "llvm/Support/ErrorHandling.h"
#include "llvm/Support/FormattedStream.h"

using namespace llvm;

#define DEBUG_TYPE "asm-printer"

// Include the auto-generated portion of the assembly writer.
#define PRINT_ALIAS_INSTR
#include "SimpleRiscGenAsmWriter.inc"

void SimpleRiscInstPrinter::printInst(const MCInst *MI, uint64_t Address,
                                      StringRef Annot,
                                      const MCSubtargetInfo &STI,
                                      raw_ostream &O) {
  // Try to print any aliases first
  if (!printAliasInstr(MI, Address, STI, O))
    printInstruction(MI, Address, STI, O);
  
  printAnnotation(O, Annot);
}

void SimpleRiscInstPrinter::printOperand(const MCInst *MI, unsigned OpNo,
                                         const MCSubtargetInfo &STI,
                                         raw_ostream &O) {
  const MCOperand &MO = MI->getOperand(OpNo);

  if (MO.isReg()) {
    printRegName(O, MO.getReg());
    return;
  }

  if (MO.isImm()) {
    O << MO.getImm();
    return;
  }

  assert(MO.isExpr() && "Unknown operand kind in printOperand");
  MAI.printExpr(O, *MO.getExpr());
}

void SimpleRiscInstPrinter::printMemOperand(const MCInst *MI, unsigned OpNo,
                                            const MCSubtargetInfo &STI,
                                            raw_ostream &O) {
  // Memory operand format: [base, offset]
  // OpNo is the base register
  // OpNo+1 is the offset (immediate or expression)
  
  const MCOperand &Base = MI->getOperand(OpNo);
  const MCOperand &Offset = MI->getOperand(OpNo + 1);

  O << "[";
  
  // Print base register
  if (Base.isReg()) {
    printRegName(O, Base.getReg());
  } else {
    O << "???";
  }

  // Print offset if non-zero
  if (Offset.isImm()) {
    int64_t OffsetVal = Offset.getImm();
    if (OffsetVal != 0) {
      O << ", ";
      if (OffsetVal > 0)
        O << "#";
      O << OffsetVal;
    }
  } else if (Offset.isExpr()) {
    O << ", ";
    MAI.printExpr(O, *Offset.getExpr());
  }

  O << "]";
}

void SimpleRiscInstPrinter::printBranchOperand(const MCInst *MI, unsigned OpNo,
                                               const MCSubtargetInfo &STI,
                                               raw_ostream &O) {
  const MCOperand &MO = MI->getOperand(OpNo);

  if (MO.isImm()) {
    // Print as immediate offset
    O << MO.getImm();
    return;
  }

  if (MO.isExpr()) {
    MAI.printExpr(O, *MO.getExpr());
    return;
  }

  llvm_unreachable("Invalid branch operand");
}
