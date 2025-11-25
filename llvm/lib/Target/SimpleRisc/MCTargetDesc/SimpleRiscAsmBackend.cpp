//===-- SimpleRiscAsmBackend.cpp - SimpleRisc Assembler Backend ----------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "SimpleRiscMCTargetDesc.h"
#include "llvm/MC/MCAsmBackend.h"
#include "llvm/MC/MCAssembler.h"
#include "llvm/MC/MCContext.h"
#include "llvm/MC/MCDirectives.h"
#include "llvm/MC/MCELFObjectWriter.h"
#include "llvm/MC/MCFixup.h"
#include "llvm/MC/MCObjectWriter.h"
#include "llvm/MC/MCSubtargetInfo.h"
#include "llvm/Support/ErrorHandling.h"
#include "llvm/Support/raw_ostream.h"

using namespace llvm;

namespace {

class SimpleRiscAsmBackend : public MCAsmBackend {
  uint8_t OSABI;

public:
  SimpleRiscAsmBackend(uint8_t OSABI)
      : MCAsmBackend(llvm::endianness::little), OSABI(OSABI) {}

  ~SimpleRiscAsmBackend() override = default;

  void applyFixup(const MCFragment &F, const MCFixup &Fixup,
                  const MCValue &Target, uint8_t *Data,
                  uint64_t Value, bool IsResolved) override;

  void relaxInstruction(MCInst &Inst, const MCSubtargetInfo &STI) const override;

  bool fixupNeedsRelaxation(const MCFixup &Fixup, uint64_t Value) const override;

  std::unique_ptr<MCObjectTargetWriter>
  createObjectTargetWriter() const override;

  unsigned getNumFixupKinds() const {
    // We have 1 target fixup kind
    return 1;
  }

  std::optional<MCFixupKind> getFixupKind(StringRef Name) const override {
    return std::nullopt;
  }

  MCFixupKindInfo getFixupKindInfo(MCFixupKind Kind) const override;

  bool writeNopData(raw_ostream &OS, uint64_t Count,
                    const MCSubtargetInfo *STI) const override;
};

} // end anonymous namespace


void SimpleRiscAsmBackend::applyFixup(const MCFragment &F, const MCFixup &Fixup,
                                      const MCValue &Target, uint8_t *Data,
                                      uint64_t Value, bool IsResolved) {
  MCFixupKind Kind = Fixup.getKind();
  
  if (Kind >= FirstLiteralRelocationKind)
    return;

  unsigned Offset = Fixup.getOffset();
  unsigned NumBytes = 4;  // All our fixups are 4 bytes

  if (!Value)
    return; // Doesn't change encoding

  // Apply the fixup
  for (unsigned i = 0; i != NumBytes; ++i) {
    Data[Offset + i] |= uint8_t((Value >> (i * 8)) & 0xff);
  }
}

void SimpleRiscAsmBackend::relaxInstruction(MCInst &Inst,
                                            const MCSubtargetInfo &STI) const {
  llvm_unreachable("SimpleRiscAsmBackend::relaxInstruction() not implemented");
}

bool SimpleRiscAsmBackend::fixupNeedsRelaxation(const MCFixup &Fixup,
                                                uint64_t Value) const {
  return false;
}

MCFixupKindInfo SimpleRiscAsmBackend::getFixupKindInfo(MCFixupKind Kind) const {
  const static MCFixupKindInfo Infos[] = {
      {"fixup_simplerisc_pcrel", 0, 32, 0},
  };

  if (Kind < FirstTargetFixupKind)
    return MCAsmBackend::getFixupKindInfo(Kind);

  assert(unsigned(Kind - FirstTargetFixupKind) < getNumFixupKinds() &&
         "Invalid kind!");
  return Infos[Kind - FirstTargetFixupKind];
}

std::unique_ptr<MCObjectTargetWriter>
SimpleRiscAsmBackend::createObjectTargetWriter() const {
  return createSimpleRiscELFObjectWriter(OSABI);
}

bool SimpleRiscAsmBackend::writeNopData(raw_ostream &OS, uint64_t Count,
                                        const MCSubtargetInfo *STI) const {
  // SimpleRisc NOP encoding: 0x00000000 (or whatever your NOP is)
  // For now, use all zeros
  if ((Count % 4) != 0)
    return false;

  for (uint64_t i = 0; i < Count; i += 4) {
    OS.write("\x00\x00\x00\x00", 4);
  }

  return true;
}

MCAsmBackend *llvm::createSimpleRiscAsmBackend(const Target &T,
                                               const MCSubtargetInfo &STI,
                                               const MCRegisterInfo &MRI,
                                               const MCTargetOptions &Options) {
  return new SimpleRiscAsmBackend(/*OSABI=*/0);
}
