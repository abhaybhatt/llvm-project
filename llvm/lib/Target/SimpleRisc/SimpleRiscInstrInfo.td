//===-- SimpleRiscInstrInfo.td - SimpleRisc Instruction Definitions -*- tablegen -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This file describes the SimpleRisc instruction set.
//
//===----------------------------------------------------------------------===//

include "SimpleRiscInstFormats.td"

//===----------------------------------------------------------------------===//
// Target-Specific Nodes
//===----------------------------------------------------------------------===//

// Type profile for CMP: takes 2 operands of same type, produces glue
def SDT_SimpleRiscCMP : SDTypeProfile<0, 2, [SDTCisSameAs<0, 1>]>;
def SimpleRiscCMP : SDNode<"SimpleRiscISD::CMP", SDT_SimpleRiscCMP, [SDNPOutGlue]>;

// Type profile for BR_CC: takes condition code, branch target, and glue
def SDT_SimpleRiscBrCC : SDTypeProfile<0, 3, [SDTCisVT<0, OtherVT>, SDTCisVT<1, i32>, SDTCisSameAs<1, 2>]>;
def SimpleRiscBR_CC : SDNode<"SimpleRiscISD::BR_CC", SDT_SimpleRiscBrCC, [SDNPHasChain, SDNPInGlue]>;

// Type profile for CALL: takes callee address, returns chain
def SDT_SimpleRiscCall : SDTypeProfile<0, -1, [SDTCisVT<0, iPTR>]>;
def SimpleRiscCALL : SDNode<"SimpleRiscISD::CALL", SDT_SimpleRiscCall, 
                            [SDNPHasChain, SDNPOptInGlue, SDNPOutGlue, SDNPVariadic]>;

// Type profile for RET: no operands, returns chain
def SimpleRiscRET : SDNode<"SimpleRiscISD::RET", SDTNone, 
                           [SDNPHasChain, SDNPOptInGlue, SDNPVariadic]>;

//===----------------------------------------------------------------------===//
// Operand Definitions
//===----------------------------------------------------------------------===//

// Immediate operand (16-bit signed)
def simm16 : Operand<i32>, ImmLeaf<i32, [{
  return isInt<16>(Imm);
}]> {
  let DecoderMethod = "decodeSImmOperand<16>";
}

// Immediate operand (16-bit unsigned)
def uimm16 : Operand<i32>, ImmLeaf<i32, [{
  return isUInt<16>(Imm);
}]> {
  let DecoderMethod = "decodeUImmOperand<16>";
}

// Branch target operand (27-bit PC-relative word offset)
def brtarget : Operand<OtherVT> {
  let EncoderMethod = "getBranchTargetOpValue";
  let DecoderMethod = "decodeBranchTarget";
  let PrintMethod = "printBranchOperand";
}

// Call target operand (27-bit PC-relative word offset)
def calltarget : Operand<i32> {
  let EncoderMethod = "getCallTargetOpValue";
  let DecoderMethod = "decodeCallTarget";
}

//===----------------------------------------------------------------------===//
// Instruction Definitions
//===----------------------------------------------------------------------===//

//===----------------------------------------------------------------------===//
// Arithmetic Instructions (Register Format)
//===----------------------------------------------------------------------===//

let isCommutable = 1, isReMaterializable = 1 in {
def ADD : SimpleRisc_Reg<OPC_ADD.Value, (outs GPR:$rd), (ins GPR:$rs1, GPR:$rs2),
                         "add", "$rd, $rs1, $rs2",
                         [(set i32:$rd, (add i32:$rs1, i32:$rs2))]>;

def MUL : SimpleRisc_Reg<OPC_MUL.Value, (outs GPR:$rd), (ins GPR:$rs1, GPR:$rs2),
                         "mul", "$rd, $rs1, $rs2",
                         [(set i32:$rd, (mul i32:$rs1, i32:$rs2))]>;

def AND : SimpleRisc_Reg<OPC_AND.Value, (outs GPR:$rd), (ins GPR:$rs1, GPR:$rs2),
                         "and", "$rd, $rs1, $rs2",
                         [(set i32:$rd, (and i32:$rs1, i32:$rs2))]>;

def OR  : SimpleRisc_Reg<OPC_OR.Value, (outs GPR:$rd), (ins GPR:$rs1, GPR:$rs2),
                         "or", "$rd, $rs1, $rs2",
                         [(set i32:$rd, (or i32:$rs1, i32:$rs2))]>;
}

def SUB : SimpleRisc_Reg<OPC_SUB.Value, (outs GPR:$rd), (ins GPR:$rs1, GPR:$rs2),
                         "sub", "$rd, $rs1, $rs2",
                         [(set i32:$rd, (sub i32:$rs1, i32:$rs2))]>;

def DIV : SimpleRisc_Reg<OPC_DIV.Value, (outs GPR:$rd), (ins GPR:$rs1, GPR:$rs2),
                         "div", "$rd, $rs1, $rs2",
                         [(set i32:$rd, (sdiv i32:$rs1, i32:$rs2))]>;

def MOD : SimpleRisc_Reg<OPC_MOD.Value, (outs GPR:$rd), (ins GPR:$rs1, GPR:$rs2),
                         "mod", "$rd, $rs1, $rs2",
                         [(set i32:$rd, (srem i32:$rs1, i32:$rs2))]>;

//===----------------------------------------------------------------------===//
// Shift Instructions (Register Format)
//===----------------------------------------------------------------------===//

def LSL : SimpleRisc_Reg<OPC_LSL.Value, (outs GPR:$rd), (ins GPR:$rs1, GPR:$rs2),
                         "lsl", "$rd, $rs1, $rs2",
                         [(set i32:$rd, (shl i32:$rs1, i32:$rs2))]>;

def LSR : SimpleRisc_Reg<OPC_LSR.Value, (outs GPR:$rd), (ins GPR:$rs1, GPR:$rs2),
                         "lsr", "$rd, $rs1, $rs2",
                         [(set i32:$rd, (srl i32:$rs1, i32:$rs2))]>;

def ASR : SimpleRisc_Reg<OPC_ASR.Value, (outs GPR:$rd), (ins GPR:$rs1, GPR:$rs2),
                         "asr", "$rd, $rs1, $rs2",
                         [(set i32:$rd, (sra i32:$rs1, i32:$rs2))]>;

//===----------------------------------------------------------------------===//
// Arithmetic Instructions (Immediate Format)
//===----------------------------------------------------------------------===//

def ADDi : SimpleRisc_Imm<OPC_ADD.Value, (outs GPR:$rd), (ins GPR:$rs1, simm16:$imm),
                          "add", "$rd, $rs1, $imm",
                          [(set i32:$rd, (add i32:$rs1, simm16:$imm))]>;

def SUBi : SimpleRisc_Imm<OPC_SUB.Value, (outs GPR:$rd), (ins GPR:$rs1, simm16:$imm),
                          "sub", "$rd, $rs1, $imm",
                          [(set i32:$rd, (sub i32:$rs1, simm16:$imm))]>;

def MULi : SimpleRisc_Imm<OPC_MUL.Value, (outs GPR:$rd), (ins GPR:$rs1, simm16:$imm),
                          "mul", "$rd, $rs1, $imm",
                          [(set i32:$rd, (mul i32:$rs1, simm16:$imm))]>;

def ANDi : SimpleRisc_Imm<OPC_AND.Value, (outs GPR:$rd), (ins GPR:$rs1, simm16:$imm),
                          "and", "$rd, $rs1, $imm",
                          [(set i32:$rd, (and i32:$rs1, simm16:$imm))]>;

def ORi  : SimpleRisc_Imm<OPC_OR.Value, (outs GPR:$rd), (ins GPR:$rs1, simm16:$imm),
                          "or", "$rd, $rs1, $imm",
                          [(set i32:$rd, (or i32:$rs1, simm16:$imm))]>;

//===----------------------------------------------------------------------===//
// Shift Instructions (Immediate Format)
//===----------------------------------------------------------------------===//

def LSLi : SimpleRisc_Imm<OPC_LSL.Value, (outs GPR:$rd), (ins GPR:$rs1, simm16:$imm),
                          "lsl", "$rd, $rs1, $imm",
                          [(set i32:$rd, (shl i32:$rs1, simm16:$imm))]>;

def LSRi : SimpleRisc_Imm<OPC_LSR.Value, (outs GPR:$rd), (ins GPR:$rs1, simm16:$imm),
                          "lsr", "$rd, $rs1, $imm",
                          [(set i32:$rd, (srl i32:$rs1, simm16:$imm))]>;

def ASRi : SimpleRisc_Imm<OPC_ASR.Value, (outs GPR:$rd), (ins GPR:$rs1, simm16:$imm),
                          "asr", "$rd, $rs1, $imm",
                          [(set i32:$rd, (sra i32:$rs1, simm16:$imm))]>;

//===----------------------------------------------------------------------===//
// Compare Instruction
//===----------------------------------------------------------------------===//

// CMP compares rs1 with operand and sets FLAGS register
// Register variant
def CMP : SimpleRisc_Reg<OPC_CMP.Value, (outs), (ins GPR:$rs1, GPR:$rs2),
                         "cmp", "$rs1, $rs2", []> {
  let Defs = [FLAGS];
  let rd = 0;  // rd is unused for CMP
  let hasSideEffects = 0;
  let mayLoad = 0;
  let mayStore = 0;
}

// Immediate variant
def CMPi : SimpleRisc_Imm<OPC_CMP.Value, (outs), (ins GPR:$rs1, simm16:$imm),
                          "cmp", "$rs1, $imm", []> {
  let Defs = [FLAGS];
  let rd = 0;  // rd is unused for CMP
  let hasSideEffects = 0;
  let mayLoad = 0;
  let mayStore = 0;
}

//===----------------------------------------------------------------------===//
// Data Movement Instructions
//===----------------------------------------------------------------------===//

// MOV - Move register to register
def MOV : SimpleRisc_Reg<OPC_MOV.Value, (outs GPR:$rd), (ins GPR:$rs2),
                         "mov", "$rd, $rs2",
                         [(set i32:$rd, i32:$rs2)]> {
  let rs1 = 0;  // rs1 is unused for MOV
  let isAsCheapAsAMove = 1;
  let isReMaterializable = 1;
}

// MOVi - Move immediate to register
def MOVi : SimpleRisc_Imm<OPC_MOV.Value, (outs GPR:$rd), (ins simm16:$imm),
                          "mov", "$rd, $imm",
                          [(set i32:$rd, simm16:$imm)]> {
  let rs1 = 0;  // rs1 is unused for MOV
}

// NOT - Bitwise NOT
def NOT : SimpleRisc_Reg<OPC_NOT.Value, (outs GPR:$rd), (ins GPR:$rs2),
                         "not", "$rd, $rs2",
                         [(set i32:$rd, (not i32:$rs2))]> {
  let rs1 = 0;  // rs1 is unused for NOT
}

//===----------------------------------------------------------------------===//
// Memory Instructions
//===----------------------------------------------------------------------===//

// LD - Load word from memory
def LD : SimpleRisc_Imm<OPC_LD.Value, (outs GPR:$rd), (ins GPR:$rs1, simm16:$imm),
                        "ld", "$rd, [$rs1, $imm]",
                        [(set i32:$rd, (load (add i32:$rs1, simm16:$imm)))]>;

// ST - Store word to memory (no pattern in instruction itself)
def ST : SimpleRisc_Imm<OPC_ST.Value, (outs), (ins GPR:$rd, GPR:$rs1, simm16:$imm),
                        "st", "$rd, [$rs1, $imm]", []>;

// Store patterns
def : Pat<(store GPR:$val, GPR:$addr),
          (ST GPR:$val, GPR:$addr, 0)>;

def : Pat<(store GPR:$val, (add GPR:$addr, simm16:$offset)),
          (ST GPR:$val, GPR:$addr, simm16:$offset)>;

//===----------------------------------------------------------------------===//
// Branch Instructions
//===----------------------------------------------------------------------===//

let isBranch = 1, isTerminator = 1 in {
  // Conditional branches (use FLAGS set by CMP)
  let Uses = [FLAGS], hasSideEffects = 0, mayLoad = 0, mayStore = 0 in {
    def BEQ : SimpleRisc_1Addr<OPC_BEQ.Value, (outs), (ins brtarget:$offset),
                               "beq", "$offset", []>;
    
    def BNE : SimpleRisc_1Addr<OPC_BNE.Value, (outs), (ins brtarget:$offset),
                               "bne", "$offset", []>;
    
    def BGT : SimpleRisc_1Addr<OPC_BGT.Value, (outs), (ins brtarget:$offset),
                               "bgt", "$offset", []>;
    
    def BLT : SimpleRisc_1Addr<OPC_BLT.Value, (outs), (ins brtarget:$offset),
                               "blt", "$offset", []>;
    
    def BGE : SimpleRisc_1Addr<OPC_BGE.Value, (outs), (ins brtarget:$offset),
                               "bge", "$offset", []>;
    
    def BLE : SimpleRisc_1Addr<OPC_BLE.Value, (outs), (ins brtarget:$offset),
                               "ble", "$offset", []>;
  }
  
  // Unconditional branch
  let isBarrier = 1, hasSideEffects = 0, mayLoad = 0, mayStore = 0 in {
    def B : SimpleRisc_1Addr<OPC_B.Value, (outs), (ins brtarget:$offset),
                             "b", "$offset",
                             [(br bb:$offset)]>;
  }
}

//===----------------------------------------------------------------------===//
// Call and Return Instructions
//===----------------------------------------------------------------------===//

let isCall = 1, Defs = [R0, R1, R2, R3], hasSideEffects = 0, mayLoad = 0, mayStore = 0 in {
  def CALL : SimpleRisc_1Addr<OPC_CALL.Value, (outs), (ins calltarget:$offset),
                              "call", "$offset", []>;
}

let isReturn = 1, isTerminator = 1, isBarrier = 1, hasSideEffects = 0, mayLoad = 0, mayStore = 0 in {
  def RET : SimpleRisc_0Addr<OPC_RET.Value, (outs), (ins),
                             "ret", "", []>;
}

//===----------------------------------------------------------------------===//
// Special Instructions
//===----------------------------------------------------------------------===//

let hasSideEffects = 0, mayLoad = 0, mayStore = 0 in {
  def NOP : SimpleRisc_0Addr<OPC_NOP.Value, (outs), (ins),
                             "nop", "", []>;
}

//===----------------------------------------------------------------------===//
// Pseudo Instructions
//===----------------------------------------------------------------------===//

// TODO: Add ADJCALLSTACKDOWN/UP pseudos when implementing full calling convention
// These require callseq_start/callseq_end nodes which will be defined in C++ code

// TODO: Add SELECT pseudo when implementing conditional move lowering

//===----------------------------------------------------------------------===//
// Target-Specific Patterns
//===----------------------------------------------------------------------===//

// Pattern to map SimpleRiscCMP node (from C++ lowering) to actual CMP instruction
def : Pat<(SimpleRiscCMP GPR:$rs1, GPR:$rs2),
          (CMP GPR:$rs1, GPR:$rs2)>;

def : Pat<(SimpleRiscCMP GPR:$rs1, simm16:$imm),
          (CMPi GPR:$rs1, simm16:$imm)>;

// Pattern to map SimpleRiscRET node to actual RET instruction
def : Pat<(SimpleRiscRET), (RET)>;

// Pattern to map SimpleRiscCALL node to actual CALL instruction
def : Pat<(SimpleRiscCALL tglobaladdr:$dst),
          (CALL tglobaladdr:$dst)>;

def : Pat<(SimpleRiscCALL texternalsym:$dst),
          (CALL texternalsym:$dst)>;
