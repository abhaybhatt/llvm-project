//===-- SimpleRiscELFObjectWriter.cpp - SimpleRisc ELF Writer ------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "SimpleRiscMCTargetDesc.h"
#include "llvm/BinaryFormat/ELF.h"
#include "llvm/MC/MCELFObjectWriter.h"
#include "llvm/MC/MCFixup.h"
#include "llvm/MC/MCObjectWriter.h"
#include "llvm/Support/ErrorHandling.h"

using namespace llvm;

namespace {
class SimpleRiscELFObjectWriter : public MCELFObjectTargetWriter {
public:
  SimpleRiscELFObjectWriter(uint8_t OSABI);

  ~SimpleRiscELFObjectWriter() override = default;

protected:
  unsigned getRelocType(const MCFixup &Fixup, const MCValue &Target,
                        bool IsPCRel) const override;
};
} // end anonymous namespace

SimpleRiscELFObjectWriter::SimpleRiscELFObjectWriter(uint8_t OSABI)
    : MCELFObjectTargetWriter(/*Is64Bit=*/false, OSABI, 
                              ELF::EM_SIMPLERISC,
                              /*HasRelocationAddend=*/false) {}

unsigned SimpleRiscELFObjectWriter::getRelocType(const MCFixup &Fixup,
                                                 const MCValue &Target,
                                                 bool IsPCRel) const {
  // Determine the type of relocation
  unsigned Type;
  unsigned Kind = Fixup.getKind();

  switch (Kind) {
  default:
    llvm_unreachable("Invalid fixup kind!");
  case FK_Data_4:
    Type = IsPCRel ? 2 : 1;  // Placeholder relocation types
    break;
  case FirstTargetFixupKind:
    Type = 2;  // PC-relative 32-bit
    break;
  }

  return Type;
}

std::unique_ptr<MCObjectTargetWriter>
llvm::createSimpleRiscELFObjectWriter(uint8_t OSABI) {
  return std::make_unique<SimpleRiscELFObjectWriter>(OSABI);
}
