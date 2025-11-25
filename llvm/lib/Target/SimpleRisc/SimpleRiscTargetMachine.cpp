//===-- SimpleRiscTargetMachine.cpp - Define TargetMachine for SimpleRisc ---===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// Implements the info about SimpleRisc target spec.
//
//===----------------------------------------------------------------------===//

#include "SimpleRiscTargetMachine.h"
#include "SimpleRisc.h"
#include "SimpleRiscTargetObjectFile.h"
#include "TargetInfo/SimpleRiscTargetInfo.h"
#include "llvm/CodeGen/Passes.h"
#include "llvm/CodeGen/TargetLoweringObjectFileImpl.h"
#include "llvm/CodeGen/TargetPassConfig.h"
#include "llvm/MC/TargetRegistry.h"
#include "llvm/Support/FormattedStream.h"
#include "llvm/Target/TargetOptions.h"

using namespace llvm;

extern "C" LLVM_EXTERNAL_VISIBILITY void LLVMInitializeSimpleRiscTarget() {
  // Register the target
  RegisterTargetMachine<SimpleRiscTargetMachine> X(getTheSimpleRisc32Target());
}

static std::string computeDataLayout(const Triple &TT) {
  // SimpleRisc is 32-bit, little-endian
  // e = little endian
  // m:e = ELF mangling
  // p:32:32 = 32-bit pointers with 32-bit alignment
  // i32:32 = 32-bit integers with 32-bit alignment
  // i64:64 = 64-bit integers with 64-bit alignment
  // f32:32 = 32-bit floats with 32-bit alignment
  // f64:64 = 64-bit floats with 64-bit alignment
  // a:0:32 = aggregates have 32-bit alignment
  // n32 = native integer width is 32 bits
  // S32 = stack alignment is 32 bits (4 bytes)
  return "e-m:e-p:32:32-i32:32-i64:64-f32:32-f64:64-a:0:32-n32-S32";
}

static Reloc::Model getEffectiveRelocModel(const Triple &TT,
                                           std::optional<Reloc::Model> RM) {
  return RM.value_or(Reloc::Static);
}

SimpleRiscTargetMachine::SimpleRiscTargetMachine(
    const Target &T, const Triple &TT, StringRef CPU, StringRef FS,
    const TargetOptions &Options, std::optional<Reloc::Model> RM,
    std::optional<CodeModel::Model> CM, CodeGenOptLevel OL, bool JIT)
    : CodeGenTargetMachineImpl(T, computeDataLayout(TT), TT, CPU, FS, Options,
                               getEffectiveRelocModel(TT, RM),
                               getEffectiveCodeModel(CM, CodeModel::Small), OL),
      TLOF(std::make_unique<TargetLoweringObjectFileELF>()) {
  initAsmInfo();
}

SimpleRiscTargetMachine::~SimpleRiscTargetMachine() = default;

const SimpleRiscSubtarget *
SimpleRiscTargetMachine::getSubtargetImpl(const Function &F) const {
  Attribute CPUAttr = F.getFnAttribute("target-cpu");
  Attribute FSAttr = F.getFnAttribute("target-features");

  std::string CPU =
      CPUAttr.isValid() ? CPUAttr.getValueAsString().str() : getTargetCPU().str();
  std::string FS =
      FSAttr.isValid() ? FSAttr.getValueAsString().str() : getTargetFeatureString().str();

  auto &I = SubtargetMap[CPU + FS];
  if (!I) {
    // This needs to be done before we create a new subtarget since any
    // creation will depend on the TM and the code generation flags on the
    // function that reside in TargetOptions.
    resetTargetOptions(F);
    I = std::make_unique<SimpleRiscSubtarget>(getTargetTriple(), CPU, FS, *this);
  }
  return I.get();
}

namespace {
/// SimpleRisc Code Generator Pass Configuration Options.
class SimpleRiscPassConfig : public TargetPassConfig {
public:
  SimpleRiscPassConfig(SimpleRiscTargetMachine &TM, PassManagerBase &PM)
      : TargetPassConfig(TM, PM) {}

  SimpleRiscTargetMachine &getSimpleRiscTargetMachine() const {
    return getTM<SimpleRiscTargetMachine>();
  }

  bool addInstSelector() override;
  void addPreEmitPass() override;
};
} // namespace

TargetPassConfig *
SimpleRiscTargetMachine::createPassConfig(PassManagerBase &PM) {
  return new SimpleRiscPassConfig(*this, PM);
}

bool SimpleRiscPassConfig::addInstSelector() {
  addPass(createSimpleRiscISelDag(getSimpleRiscTargetMachine(), getOptLevel()));
  return false;
}

void SimpleRiscPassConfig::addPreEmitPass() {
  // Add passes that need to run just before emission
  // For example: branch relaxation, delay slot filler, etc.
}
