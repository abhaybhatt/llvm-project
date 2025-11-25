//===-- SimpleRiscTargetMachine.h - Define TargetMachine for SimpleRisc -*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This file declares the SimpleRisc specific subclass of TargetMachine.
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_SIMPLERISC_SIMPLERISCTARGETMACHINE_H
#define LLVM_LIB_TARGET_SIMPLERISC_SIMPLERISCTARGETMACHINE_H

#include "SimpleRiscSubtarget.h"
#include "llvm/CodeGen/CodeGenTargetMachineImpl.h"
#include <optional>

namespace llvm {

class SimpleRiscTargetMachine : public CodeGenTargetMachineImpl {
  std::unique_ptr<TargetLoweringObjectFile> TLOF;
  mutable StringMap<std::unique_ptr<SimpleRiscSubtarget>> SubtargetMap;

public:
  SimpleRiscTargetMachine(const Target &T, const Triple &TT, StringRef CPU,
                          StringRef FS, const TargetOptions &Options,
                          std::optional<Reloc::Model> RM,
                          std::optional<CodeModel::Model> CM, CodeGenOptLevel OL,
                          bool JIT);

  ~SimpleRiscTargetMachine() override;

  const SimpleRiscSubtarget *getSubtargetImpl(const Function &F) const override;
  const SimpleRiscSubtarget *getSubtargetImpl() const = delete;

  TargetPassConfig *createPassConfig(PassManagerBase &PM) override;

  TargetLoweringObjectFile *getObjFileLowering() const override {
    return TLOF.get();
  }
};

} // end namespace llvm

#endif // LLVM_LIB_TARGET_SIMPLERISC_SIMPLERISCTARGETMACHINE_H
