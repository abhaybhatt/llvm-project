//===-- SimpleRiscTargetInfo.cpp - SimpleRisc Target Implementation -------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "TargetInfo/SimpleRiscTargetInfo.h"
#include "llvm/MC/TargetRegistry.h"
#include "llvm/Support/Compiler.h"

using namespace llvm;

Target &llvm::getTheSimpleRisc32Target() {
  static Target TheSimpleRisc32Target;
  return TheSimpleRisc32Target;
}

extern "C" LLVM_EXTERNAL_VISIBILITY void LLVMInitializeSimpleRiscTargetInfo() {
  RegisterTarget<Triple::simple_risc32> X(getTheSimpleRisc32Target(), "simple_risc32",
                                          "32-bit SimpleRisc", "SimpleRisc");
}