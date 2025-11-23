//===-- SimpleRiscTargetInfo.h - SimpleRisc Target Implementation -*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_SIMPLERISC_TARGETINFO_SIMPLERISCTARGETINFO_H
#define LLVM_LIB_TARGET_SIMPLERISC_TARGETINFO_SIMPLERISCTARGETINFO_H

namespace llvm {

class Target;

Target &getTheSimpleRisc32Target();

} // namespace llvm

#endif // LLVM_LIB_TARGET_SIMPLERISC_TARGETINFO_SIMPLERISCTARGETINFO_H