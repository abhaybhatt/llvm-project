//===-- SimpleRiscMCTargetDesc.cpp - SimpleRisc Target Descriptions ------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This file provides SimpleRisc specific target descriptions.
//
//===----------------------------------------------------------------------===//

#include "SimpleRiscMCTargetDesc.h"
#include "SimpleRiscInstPrinter.h"
#include "SimpleRiscMCAsmInfo.h"
#include "../TargetInfo/SimpleRiscTargetInfo.h"
#include "llvm/MC/MCInstrInfo.h"
#include "llvm/MC/MCRegisterInfo.h"
#include "llvm/MC/MCSubtargetInfo.h"
#include "llvm/MC/TargetRegistry.h"
#include "llvm/MC/MCObjectFileInfo.h"
#include "llvm/MC/MCStreamer.h"
#include "llvm/MC/MCELFStreamer.h"

using namespace llvm;

#define GET_INSTRINFO_MC_DESC
#define GET_INSTRINFO_MC_HELPERS
#include "SimpleRiscGenInstrInfo.inc"

#define GET_SUBTARGETINFO_MC_DESC
#include "SimpleRiscGenSubtargetInfo.inc"

#define GET_REGINFO_MC_DESC
#include "SimpleRiscGenRegisterInfo.inc"

static MCInstrInfo *createSimpleRiscMCInstrInfo() {
  MCInstrInfo *X = new MCInstrInfo();
  InitSimpleRiscMCInstrInfo(X);
  return X;
}

static MCRegisterInfo *createSimpleRiscMCRegisterInfo(const Triple &TT) {
  MCRegisterInfo *X = new MCRegisterInfo();
  InitSimpleRiscMCRegisterInfo(X, SimpleRisc::R15);
  return X;
}

static MCSubtargetInfo *
createSimpleRiscMCSubtargetInfo(const Triple &TT, StringRef CPU, StringRef FS) {
  if (CPU.empty())
    CPU = "generic";
  return createSimpleRiscMCSubtargetInfoImpl(TT, CPU, /*TuneCPU*/ CPU, FS);
}

static MCAsmInfo *createSimpleRiscMCAsmInfo(const MCRegisterInfo &MRI,
                                            const Triple &TT,
                                            const MCTargetOptions &Options) {
  return new SimpleRiscMCAsmInfo(TT);
}

static MCInstPrinter *createSimpleRiscMCInstPrinter(const Triple &T,
                                                    unsigned SyntaxVariant,
                                                    const MCAsmInfo &MAI,
                                                    const MCInstrInfo &MII,
                                                    const MCRegisterInfo &MRI) {
  return new SimpleRiscInstPrinter(MAI, MII, MRI);
}

static MCObjectFileInfo *
createSimpleRiscMCObjectFileInfo(MCContext &Ctx, bool PIC,
                                 bool LargeCodeModel = false) {
  MCObjectFileInfo *MOFI = new MCObjectFileInfo();
  MOFI->initMCObjectFileInfo(Ctx, PIC, LargeCodeModel);
  return MOFI;
}

static MCStreamer *createSimpleRiscELFStreamer(const Triple &T, MCContext &Ctx,
                                               std::unique_ptr<MCAsmBackend> &&MAB,
                                               std::unique_ptr<MCObjectWriter> &&MOW,
                                               std::unique_ptr<MCCodeEmitter> &&MCE) {
  return createELFStreamer(Ctx, std::move(MAB), std::move(MOW), std::move(MCE));
}

extern "C" LLVM_EXTERNAL_VISIBILITY void LLVMInitializeSimpleRiscTargetMC() {
  // Register the MC asm info.
  RegisterMCAsmInfoFn X(getTheSimpleRisc32Target(), createSimpleRiscMCAsmInfo);

  // Register the MC object file info.
  TargetRegistry::RegisterMCObjectFileInfo(getTheSimpleRisc32Target(),
                                           createSimpleRiscMCObjectFileInfo);

  // Register the MC instruction info.
  TargetRegistry::RegisterMCInstrInfo(getTheSimpleRisc32Target(),
                                      createSimpleRiscMCInstrInfo);

  // Register the MC register info.
  TargetRegistry::RegisterMCRegInfo(getTheSimpleRisc32Target(),
                                    createSimpleRiscMCRegisterInfo);

  // Register the MC subtarget info.
  TargetRegistry::RegisterMCSubtargetInfo(getTheSimpleRisc32Target(),
                                          createSimpleRiscMCSubtargetInfo);

  // Register the MCInstPrinter.
  TargetRegistry::RegisterMCInstPrinter(getTheSimpleRisc32Target(),
                                        createSimpleRiscMCInstPrinter);

  // Register the MC code emitter.
  TargetRegistry::RegisterMCCodeEmitter(getTheSimpleRisc32Target(),
                                        createSimpleRiscMCCodeEmitter);

  // Register the ASM backend.
  TargetRegistry::RegisterMCAsmBackend(getTheSimpleRisc32Target(),
                                       createSimpleRiscAsmBackend);

  // Register the ELF streamer.
  TargetRegistry::RegisterELFStreamer(getTheSimpleRisc32Target(),
                                      createSimpleRiscELFStreamer);
}
