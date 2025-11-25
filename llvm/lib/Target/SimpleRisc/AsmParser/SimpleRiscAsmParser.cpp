//===-- SimpleRiscAsmParser.cpp - Parse SimpleRisc assembly --------------===//

#include "../MCTargetDesc/SimpleRiscMCTargetDesc.h"
#include "../TargetInfo/SimpleRiscTargetInfo.h"
#include "llvm/MC/MCParser/MCTargetAsmParser.h"
#include "llvm/MC/MCStreamer.h"
#include "llvm/MC/MCContext.h"
#include "llvm/MC/MCInst.h"
#include "llvm/MC/TargetRegistry.h"

using namespace llvm;

namespace {
class SimpleRiscAsmParser : public MCTargetAsmParser {
public:
  SimpleRiscAsmParser(const MCSubtargetInfo &STI, MCAsmParser &Parser,
                      const MCInstrInfo &MII, const MCTargetOptions &Options)
      : MCTargetAsmParser(Options, STI, MII) {}

  bool parseRegister(MCRegister &Reg, SMLoc &StartLoc, SMLoc &EndLoc) override {
    return true; // Not implemented
  }

  ParseStatus tryParseRegister(MCRegister &Reg, SMLoc &StartLoc,
                                SMLoc &EndLoc) override {
    return ParseStatus::NoMatch;
  }

  bool parseInstruction(ParseInstructionInfo &Info, StringRef Name,
                       SMLoc NameLoc, OperandVector &Operands) override {
    return true; // Not implemented
  }

  bool matchAndEmitInstruction(SMLoc IDLoc, unsigned &Opcode,
                               OperandVector &Operands, MCStreamer &Out,
                               uint64_t &ErrorInfo,
                               bool MatchingInlineAsm) override {
    return true; // Not implemented
  }

  void convertToMapAndConstraints(unsigned Kind,
                                  const OperandVector &Operands) override {
    // Not implemented
  }
};
}

extern "C" LLVM_EXTERNAL_VISIBILITY void LLVMInitializeSimpleRiscAsmParser() {
  RegisterMCAsmParser<SimpleRiscAsmParser> X(getTheSimpleRisc32Target());
}
