//===-- SimpleRiscMCCodeEmitter.cpp - Convert SimpleRisc code to machine code --===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This file implements the SimpleRiscMCCodeEmitter class.
//
//===----------------------------------------------------------------------===//

#include "SimpleRiscMCTargetDesc.h"
#include "llvm/ADT/Statistic.h"
#include "llvm/MC/MCCodeEmitter.h"
#include "llvm/MC/MCContext.h"
#include "llvm/MC/MCExpr.h"
#include "llvm/MC/MCFixup.h"
#include "llvm/MC/MCInst.h"
#include "llvm/MC/MCInstrInfo.h"
#include "llvm/MC/MCRegisterInfo.h"
#include "llvm/MC/MCSubtargetInfo.h"
#include "llvm/Support/Casting.h"
#include "llvm/Support/EndianStream.h"
#include "llvm/Support/raw_ostream.h"

using namespace llvm;

#define DEBUG_TYPE "mccodeemitter"

STATISTIC(MCNumEmitted, "Number of MC instructions emitted");

namespace {
class SimpleRiscMCCodeEmitter : public MCCodeEmitter {
  const MCInstrInfo &MCII;
  MCContext &Ctx;

public:
  SimpleRiscMCCodeEmitter(const MCInstrInfo &MCII, MCContext &Ctx)
      : MCII(MCII), Ctx(Ctx) {}

  ~SimpleRiscMCCodeEmitter() override = default;

  void encodeInstruction(const MCInst &MI, SmallVectorImpl<char> &CB,
                         SmallVectorImpl<MCFixup> &Fixups,
                         const MCSubtargetInfo &STI) const override;

  // Get binary encoding for operands
  unsigned getMachineOpValue(const MCInst &MI, const MCOperand &MO,
                             SmallVectorImpl<MCFixup> &Fixups,
                             const MCSubtargetInfo &STI) const;

  unsigned getRegisterOpValue(const MCInst &MI, unsigned OpIdx,
                              SmallVectorImpl<MCFixup> &Fixups,
                              const MCSubtargetInfo &STI) const;

  unsigned getImmOpValue(const MCInst &MI, unsigned OpIdx,
                         SmallVectorImpl<MCFixup> &Fixups,
                         const MCSubtargetInfo &STI) const;

  unsigned getBranchTargetOpValue(const MCInst &MI, unsigned OpIdx,
                                  SmallVectorImpl<MCFixup> &Fixups,
                                  const MCSubtargetInfo &STI) const;

  unsigned getCallTargetOpValue(const MCInst &MI, unsigned OpIdx,
                                SmallVectorImpl<MCFixup> &Fixups,
                                const MCSubtargetInfo &STI) const;

  unsigned getMemoryOpValue(const MCInst &MI, unsigned OpIdx,
                            SmallVectorImpl<MCFixup> &Fixups,
                            const MCSubtargetInfo &STI) const;

  uint64_t getBinaryCodeForInstr(const MCInst &MI,
                                 SmallVectorImpl<MCFixup> &Fixups,
                                 const MCSubtargetInfo &STI) const;
};
} // end anonymous namespace

// Define SimpleRisc fixups
enum SimpleRiscFixups {
  fixup_simplerisc_pcrel = FirstTargetFixupKind
};

MCCodeEmitter *llvm::createSimpleRiscMCCodeEmitter(const MCInstrInfo &MCII,
                                                   MCContext &Ctx) {
  return new SimpleRiscMCCodeEmitter(MCII, Ctx);
}

void SimpleRiscMCCodeEmitter::encodeInstruction(
    const MCInst &MI, SmallVectorImpl<char> &CB,
    SmallVectorImpl<MCFixup> &Fixups, const MCSubtargetInfo &STI) const {
  
  // Get the binary encoding from TableGen
  uint32_t Binary = getBinaryCodeForInstr(MI, Fixups, STI);

  ++MCNumEmitted; // Keep track of the # of mi's emitted

  // Emit as little-endian 32-bit value
  support::endian::write<uint32_t>(CB, Binary, llvm::endianness::little);
}

unsigned SimpleRiscMCCodeEmitter::getMachineOpValue(
    const MCInst &MI, const MCOperand &MO, SmallVectorImpl<MCFixup> &Fixups,
    const MCSubtargetInfo &STI) const {
  
  if (MO.isReg())
    return Ctx.getRegisterInfo()->getEncodingValue(MO.getReg());

  if (MO.isImm())
    return static_cast<unsigned>(MO.getImm());

  // MO must be an expression
  assert(MO.isExpr());

  const MCExpr *Expr = MO.getExpr();
  MCExpr::ExprKind Kind = Expr->getKind();

  if (Kind == MCExpr::Constant) {
    return llvm::cast<MCConstantExpr>(Expr)->getValue();
  }

  // Must be a symbolic expression - needs a fixup
  // For now, return 0 and let the fixup handle it
  return 0;
}

unsigned SimpleRiscMCCodeEmitter::getRegisterOpValue(
    const MCInst &MI, unsigned OpIdx, SmallVectorImpl<MCFixup> &Fixups,
    const MCSubtargetInfo &STI) const {
  
  const MCOperand &MO = MI.getOperand(OpIdx);
  assert(MO.isReg() && "Expected register operand");
  
  return Ctx.getRegisterInfo()->getEncodingValue(MO.getReg());
}

unsigned SimpleRiscMCCodeEmitter::getImmOpValue(
    const MCInst &MI, unsigned OpIdx, SmallVectorImpl<MCFixup> &Fixups,
    const MCSubtargetInfo &STI) const {
  
  const MCOperand &MO = MI.getOperand(OpIdx);
  
  if (MO.isImm())
    return static_cast<unsigned>(MO.getImm());

  // Must be an expression
  assert(MO.isExpr() && "Expected immediate or expression");
  
  // For now, return 0 and let fixup handle it
  return 0;
}

unsigned SimpleRiscMCCodeEmitter::getBranchTargetOpValue(
    const MCInst &MI, unsigned OpIdx, SmallVectorImpl<MCFixup> &Fixups,
    const MCSubtargetInfo &STI) const {
  
  const MCOperand &MO = MI.getOperand(OpIdx);

  if (MO.isImm())
    return static_cast<unsigned>(MO.getImm());

  assert(MO.isExpr() && "Expected immediate or expression");

  // Add a fixup for the branch target
  Fixups.push_back(MCFixup::create(0, MO.getExpr(),
                                   MCFixupKind(fixup_simplerisc_pcrel)));
  
  return 0;
}

unsigned SimpleRiscMCCodeEmitter::getCallTargetOpValue(
    const MCInst &MI, unsigned OpIdx, SmallVectorImpl<MCFixup> &Fixups,
    const MCSubtargetInfo &STI) const {
  return getBranchTargetOpValue(MI, OpIdx, Fixups, STI);
}

unsigned SimpleRiscMCCodeEmitter::getMemoryOpValue(
    const MCInst &MI, unsigned OpIdx, SmallVectorImpl<MCFixup> &Fixups,
    const MCSubtargetInfo &STI) const {
  
  // Memory operand consists of base register + offset
  // This function should encode both into the instruction
  
  unsigned Encoding = 0;
  
  // Base register (OpIdx)
  const MCOperand &Base = MI.getOperand(OpIdx);
  if (Base.isReg()) {
    unsigned BaseReg = Ctx.getRegisterInfo()->getEncodingValue(Base.getReg());
    Encoding |= (BaseReg & 0xF);  // 4 bits for base register
  }
  
  // Offset (OpIdx + 1)
  const MCOperand &Offset = MI.getOperand(OpIdx + 1);
  if (Offset.isImm()) {
    unsigned OffsetVal = static_cast<unsigned>(Offset.getImm()) & 0xFFFF;  // 16 bits
    Encoding |= (OffsetVal << 4);  // Shift offset to upper bits
  }
  
  return Encoding;
}

// Include the auto-generated encoder methods
#include "SimpleRiscGenMCCodeEmitter.inc"
