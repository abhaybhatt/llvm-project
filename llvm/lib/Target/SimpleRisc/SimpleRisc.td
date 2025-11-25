include "llvm/Target/Target.td"

//===----------------------------------------------------------------------===//
// SimpleRisc subtarget features and instruction predicates.
//===----------------------------------------------------------------------===//

// SimpleRisc is a 32-bit architecture
// HwMode can be added later if we need to support multiple modes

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

def : ProcessorModel<"generic", NoSchedModel, []>;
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