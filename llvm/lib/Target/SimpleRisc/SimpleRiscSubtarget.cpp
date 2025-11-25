//===-- SimpleRiscSubtarget.cpp - SimpleRisc Subtarget Information -------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This file implements the SimpleRisc specific subclass of TargetSubtargetInfo.
//
//===----------------------------------------------------------------------===//

#include "SimpleRiscSubtarget.h"
#include "SimpleRisc.h"
#include "SimpleRiscTargetMachine.h"
#include "llvm/MC/TargetRegistry.h"
#include "llvm/Support/Debug.h"

using namespace llvm;

#define DEBUG_TYPE "simplerisc-subtarget"

#define GET_SUBTARGETINFO_TARGET_DESC
#define GET_SUBTARGETINFO_CTOR
#include "SimpleRiscGenSubtargetInfo.inc"

void SimpleRiscSubtarget::anchor() {}

SimpleRiscSubtarget::SimpleRiscSubtarget(const Triple &TT, StringRef CPU,
                                         StringRef FS, const TargetMachine &TM)
    : SimpleRiscGenSubtargetInfo(TT, CPU, /*TuneCPU*/ CPU, FS),
      InstrInfo(*this), TLInfo(TM, *this), FrameLowering(*this), RegInfo() {
  
  // Parse features string and set subtarget options
  ParseSubtargetFeatures(CPU, /*TuneCPU*/ CPU, FS);
}
