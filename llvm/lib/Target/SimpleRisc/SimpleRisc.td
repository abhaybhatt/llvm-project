include "llvm/Target/Target.td"

//===----------------------------------------------------------------------===//
// SimpleRisc subtarget features and instruction predicates.
//===----------------------------------------------------------------------===//

//different hardware type 32 bit, 64 bit

def SimpleRisc32            : HwMode<"-64bit">;

//===----------------------------------------------------------------------===//
// Registers, calling conventions, instruction descriptions.
//===----------------------------------------------------------------------===//

include "SimpleRiscRegisterInfo.td"
include "SimpleRiscCallingConv.td"
include "SimpleRiscInstrInfo.td"

//===----------------------------------------------------------------------===//
// SimpleRisc processors supported.
//===----------------------------------------------------------------------===//

//different processor type(different pipelines etc)
//clang -target myrisc -mcpu=<abhay>

def : Processor<"abhay", NoItineraries, []>;

//===----------------------------------------------------------------------===//
// Define the SimpleRisc target.
//===----------------------------------------------------------------------===//


def SimpleRiscInstrInfo : InstrInfo {
  let guessInstructionProperties = 0;
}

def SimpleRiscAsmParser : AsmParser {
  let ShouldEmitMatchRegisterAltName = 1;
}

def SimpleRiscAsmWriter : AsmWriter {
  int PassSubtarget = 1;
}

def SimpleRisc : Target {
  let InstructionSet = SimpleRiscInstrInfo;
  let AssemblyParsers = [SimpleRiscAsmParser];
  let AssemblyWriters = [SimpleRiscAsmWriter];
}   