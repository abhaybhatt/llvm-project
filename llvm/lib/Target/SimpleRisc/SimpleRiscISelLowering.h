//===-- SimpleRiscISelLowering.h - SimpleRisc DAG Lowering Interface -*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This file defines the interfaces that SimpleRisc uses to lower LLVM code into a
// selection DAG.
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_TARGET_SIMPLERISC_SIMPLERISCISEL_LOWERING_H
#define LLVM_LIB_TARGET_SIMPLERISC_SIMPLERISCISEL_LOWERING_H

#include "SimpleRisc.h"
#include "llvm/CodeGen/SelectionDAG.h"
#include "llvm/CodeGen/TargetLowering.h"

namespace llvm {
class SimpleRiscSubtarget;

namespace SimpleRiscISD {
enum NodeType : unsigned {
  FIRST_NUMBER = ISD::BUILTIN_OP_END,
  
  // Return with a flag operand
  RET,
  
  // Call instruction
  CALL,
  
  // Compare instruction that sets FLAGS register
  CMP,
  
  // Branch on condition code (reads FLAGS register)
  BR_CC,
  
  // Wrapper for global addresses, external symbols, etc.
  Wrapper
};
} // end namespace SimpleRiscISD

class SimpleRiscTargetLowering : public TargetLowering {
  const SimpleRiscSubtarget &Subtarget;

public:
  explicit SimpleRiscTargetLowering(const TargetMachine &TM,
                                    const SimpleRiscSubtarget &STI);

  // Provide custom lowering hooks
  SDValue LowerOperation(SDValue Op, SelectionDAG &DAG) const override;

  // Lower incoming formal arguments
  SDValue LowerFormalArguments(SDValue Chain, CallingConv::ID CallConv,
                                bool IsVarArg,
                                const SmallVectorImpl<ISD::InputArg> &Ins,
                                const SDLoc &DL, SelectionDAG &DAG,
                                SmallVectorImpl<SDValue> &InVals) const override;

  // Lower return values
  SDValue LowerReturn(SDValue Chain, CallingConv::ID CallConv, bool IsVarArg,
                      const SmallVectorImpl<ISD::OutputArg> &Outs,
                      const SmallVectorImpl<SDValue> &OutVals, const SDLoc &DL,
                      SelectionDAG &DAG) const override;

  // Lower function calls
  SDValue LowerCall(TargetLowering::CallLoweringInfo &CLI,
                    SmallVectorImpl<SDValue> &InVals) const override;

  const char *getTargetNodeName(unsigned Opcode) const override;

private:
  // Lower specific operations
  SDValue LowerBRCOND(SDValue Op, SelectionDAG &DAG) const;
  SDValue LowerSETCC(SDValue Op, SelectionDAG &DAG) const;
  SDValue LowerSELECT(SDValue Op, SelectionDAG &DAG) const;
  SDValue LowerGlobalAddress(SDValue Op, SelectionDAG &DAG) const;
  SDValue LowerExternalSymbol(SDValue Op, SelectionDAG &DAG) const;
};

} // end namespace llvm

#endif // LLVM_LIB_TARGET_SIMPLERISC_SIMPLERISCISEL_LOWERING_H
