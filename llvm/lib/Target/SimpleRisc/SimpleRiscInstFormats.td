
//===----------------------------------------------------------------------===//
//
// This file describes the SimpleRisc instruction formats.
//
// All instructions are 32 bits wide with the following global rules:
//   - Opcode: 5 bits at positions [31:27]
//   - I-bit: 1 bit at position [26] (distinguishes register vs immediate)
//   - 16 registers, each encoded using 4 bits
//
//===----------------------------------------------------------------------===//

//===----------------------------------------------------------------------===//
// Opcode Definitions
//===----------------------------------------------------------------------===//
// Define opcodes as a class to ensure type safety and consistency

class SimpleRiscOpcode<bits<5> val> {
  bits<5> Value = val;
}

// Arithmetic and Logic Operations
def OPC_ADD  : SimpleRiscOpcode<0b00000>;
def OPC_SUB  : SimpleRiscOpcode<0b00001>;
def OPC_MUL  : SimpleRiscOpcode<0b00010>;
def OPC_DIV  : SimpleRiscOpcode<0b00011>;
def OPC_MOD  : SimpleRiscOpcode<0b00100>;
def OPC_CMP  : SimpleRiscOpcode<0b00101>;
def OPC_AND  : SimpleRiscOpcode<0b00110>;
def OPC_OR   : SimpleRiscOpcode<0b00111>;

// Shift Operations
def OPC_LSL  : SimpleRiscOpcode<0b01010>;
def OPC_LSR  : SimpleRiscOpcode<0b01011>;
def OPC_ASR  : SimpleRiscOpcode<0b01100>;

// Special Operations
def OPC_NOP  : SimpleRiscOpcode<0b01101>;
def OPC_NOT  : SimpleRiscOpcode<0b01000>;
def OPC_MOV  : SimpleRiscOpcode<0b01001>;

// Memory Operations
def OPC_LD   : SimpleRiscOpcode<0b01110>;
def OPC_ST   : SimpleRiscOpcode<0b01111>;

// Branch and Control Flow
def OPC_BEQ  : SimpleRiscOpcode<0b10000>;
def OPC_BGT  : SimpleRiscOpcode<0b10001>;
def OPC_B    : SimpleRiscOpcode<0b10010>;
def OPC_CALL : SimpleRiscOpcode<0b10011>;
def OPC_RET  : SimpleRiscOpcode<0b10100>;

//===----------------------------------------------------------------------===//
// Base Instruction Class
//===----------------------------------------------------------------------===//

class SimpleRiscInst<dag outs, dag ins, string opcodestr, string argstr, 
                     list<dag> pattern, InstrItinClass itin>
  : Instruction {
  field bits<32> Inst;
  field bits<32> SoftFail = 0;

  let Namespace = "SimpleRisc";
  let Size = 4;  // 32-bit instructions

  dag OutOperandList = outs;
  dag InOperandList = ins;
  let AsmString = opcodestr # "\t" # argstr;
  let Pattern = pattern;
  let Itinerary = itin;

  // Common fields
  bits<5> opcode;
  let Inst{31-27} = opcode;
}

//===----------------------------------------------------------------------===//
// Format 0: Zero-address format (RET, NOP)
//===----------------------------------------------------------------------===//
// Used by zero-operand instructions
// Encoding:
//   [31:27] = opcode
//   [26:0]  = unused (ignored)

class SimpleRisc_0Addr<bits<5> op, dag outs, dag ins, string opcodestr,
                       string argstr, list<dag> pattern>
  : SimpleRiscInst<outs, ins, opcodestr, argstr, pattern, NoItinerary> {
  let opcode = op;
  
  // Bits [26:0] are unused
  let Inst{26-0} = 0;
}

//===----------------------------------------------------------------------===//
// Format 1: One-address branch and call format
//===----------------------------------------------------------------------===//
// Used by: CALL, B, BEQ, BGT
// Encoding:
//   [31:27] = opcode
//   [26:0]  = PC-relative signed offset (word distance)
//
// Offset calculation: offset = (targetPC - currentPC) / 4

class SimpleRisc_1Addr<bits<5> op, dag outs, dag ins, string opcodestr,
                       string argstr, list<dag> pattern>
  : SimpleRiscInst<outs, ins, opcodestr, argstr, pattern, NoItinerary> {
  bits<27> offset;
  
  let opcode = op;
  let Inst{26-0} = offset;
}

//===----------------------------------------------------------------------===//
// Format 2: Three-address register format (I = 0)
//===----------------------------------------------------------------------===//
// Used by: add, sub, mul, div, mod, and, or, lsl, lsr, asr (register variants)
// Encoding:
//   [31:27] = opcode
//   [26]    = I = 0
//   [25:22] = rd (destination register)
//   [21:18] = rs1 (source register 1)
//   [17:14] = rs2 (source register 2)
//   [13:0]  = reserved (must be zero)

class SimpleRisc_Reg<bits<5> op, dag outs, dag ins, string opcodestr,
                     string argstr, list<dag> pattern>
  : SimpleRiscInst<outs, ins, opcodestr, argstr, pattern, NoItinerary> {
  bits<4> rd;
  bits<4> rs1;
  bits<4> rs2;
  
  let opcode = op;
  let Inst{26} = 0;        // I = 0 for register format
  let Inst{25-22} = rd;
  let Inst{21-18} = rs1;
  let Inst{17-14} = rs2;
  let Inst{13-0} = 0;      // Reserved bits
}

//===----------------------------------------------------------------------===//
// Format 3: Three-address immediate format (I = 1)
//===----------------------------------------------------------------------===//
// Used by: ALU-immediate ops, cmp, not, mov, load, store
// Encoding:
//   [31:27] = opcode
//   [26]    = I = 1
//   [25:22] = rd (destination register)
//   [21:18] = rs1 (source register 1)
//   [17:16] = modifier (2 bits)
//             00 = default (sign-extend 16-bit constant)
//             01 = "u" immediate (zero-extend)
//             10 = "h" immediate (load high part)
//   [15:0]  = 16-bit immediate constant
//
// Special cases:
//   - cmp: rd is unused
//   - not, mov: rs1 is unused
//   - ld: rd = dest, rs1 = base, imm = offset
//   - st: rd = source, rs1 = base, imm = offset

class SimpleRisc_Imm<bits<5> op, dag outs, dag ins, string opcodestr,
                     string argstr, list<dag> pattern>
  : SimpleRiscInst<outs, ins, opcodestr, argstr, pattern, NoItinerary> {
  bits<4> rd;
  bits<4> rs1;
  bits<2> modifier = 0b00;  // Default: sign-extend
  bits<16> imm;
  
  let opcode = op;
  let Inst{26} = 1;         // I = 1 for immediate format
  let Inst{25-22} = rd;
  let Inst{21-18} = rs1;
  let Inst{17-16} = modifier;
  let Inst{15-0} = imm;
}

//===----------------------------------------------------------------------===//
// Specialized Immediate Format Variants
//===----------------------------------------------------------------------===//

// Immediate format with "u" modifier (zero-extend)
class SimpleRisc_ImmU<bits<5> op, dag outs, dag ins, string opcodestr,
                      string argstr, list<dag> pattern>
  : SimpleRisc_Imm<op, outs, ins, opcodestr, argstr, pattern> {
  let modifier = 0b01;  // Zero-extend
}

// Immediate format with "h" modifier (load high part)
class SimpleRisc_ImmH<bits<5> op, dag outs, dag ins, string opcodestr,
                      string argstr, list<dag> pattern>
  : SimpleRisc_Imm<op, outs, ins, opcodestr, argstr, pattern> {
  let modifier = 0b10;  // Load high part
}

//===----------------------------------------------------------------------===//
// Pseudo Instructions
//===----------------------------------------------------------------------===//
// Base class for pseudo instructions that don't have encoding

class Pseudo<dag outs, dag ins, string opcodestr, string argstr, 
             list<dag> pattern>
  : SimpleRiscInst<outs, ins, opcodestr, argstr, pattern, NoItinerary> {
  let isPseudo = 1;
  let isCodeGenOnly = 1;
}
