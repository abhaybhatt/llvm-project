//===-- SimpleRiscISelLowering.cpp - SimpleRisc DAG Lowering Implementation --===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This file implements the SimpleRiscTargetLowering class.
//
//===----------------------------------------------------------------------===//

#include "SimpleRiscISelLowering.h"
#include "SimpleRisc.h"
#include "SimpleRiscSubtarget.h"
#include "SimpleRiscTargetMachine.h"
#include "llvm/CodeGen/CallingConvLower.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/CodeGen/MachineFrameInfo.h"
#include "llvm/CodeGen/MachineFunction.h"
#include "llvm/CodeGen/MachineInstrBuilder.h"
#include "llvm/CodeGen/MachineRegisterInfo.h"
#include "llvm/CodeGen/SelectionDAG.h"
#include "llvm/CodeGen/TargetLoweringObjectFileImpl.h"
#include "llvm/CodeGen/ValueTypes.h"
#include "llvm/IR/DiagnosticInfo.h"
#include "llvm/IR/DiagnosticPrinter.h"
#include "llvm/Support/Debug.h"
#include "llvm/Support/ErrorHandling.h"

using namespace llvm;

#define DEBUG_TYPE "simplerisc-lower"

#include "SimpleRiscGenCallingConv.inc"

SimpleRiscTargetLowering::SimpleRiscTargetLowering(const TargetMachine &TM,
                                                   const SimpleRiscSubtarget &STI)
    : TargetLowering(TM), Subtarget(STI) {
  
  // Set up the register classes
  addRegisterClass(MVT::i32, &SimpleRisc::GPRRegClass);

  // Compute derived properties from the register classes
  computeRegisterProperties(STI.getRegisterInfo());

  // Set scheduling preference
  setSchedulingPreference(Sched::RegPressure);

  // Set operations that need custom lowering
  setOperationAction(ISD::BR_CC, MVT::i32, Custom);
  setOperationAction(ISD::BRCOND, MVT::Other, Custom);
  setOperationAction(ISD::SETCC, MVT::i32, Expand);  // Expand to branches
  setOperationAction(ISD::SELECT, MVT::i32, Custom);  // Custom lowering to branches
  setOperationAction(ISD::GlobalAddress, MVT::i32, Custom);
  setOperationAction(ISD::ExternalSymbol, MVT::i32, Custom);

  // We don't have native support for these
  setOperationAction(ISD::BR_JT, MVT::Other, Expand);
  setOperationAction(ISD::SELECT_CC, MVT::i32, Expand);
  
  // Set operation actions for operations we don't support
  setOperationAction(ISD::SIGN_EXTEND_INREG, MVT::i1, Expand);
  setOperationAction(ISD::SIGN_EXTEND_INREG, MVT::i8, Expand);
  setOperationAction(ISD::SIGN_EXTEND_INREG, MVT::i16, Expand);
  
  // Operations needed for branch/select expansion
  setOperationAction(ISD::TRUNCATE, MVT::i1, Expand);
  setOperationAction(ISD::ZERO_EXTEND, MVT::i32, Legal);
  setOperationAction(ISD::SIGN_EXTEND, MVT::i32, Legal);
  setOperationAction(ISD::ANY_EXTEND, MVT::i32, Legal);
  
  // Make i1 operations legal/expand
  setOperationAction(ISD::AND, MVT::i1, Promote);
  setOperationAction(ISD::OR, MVT::i1, Promote);
  setOperationAction(ISD::XOR, MVT::i1, Promote);

  // Set stack pointer register
  setStackPointerRegisterToSaveRestore(SimpleRisc::R14);

  // Set minimum function alignment (4-byte aligned)
  setMinFunctionAlignment(Align(4));
}

const char *SimpleRiscTargetLowering::getTargetNodeName(unsigned Opcode) const {
  switch ((SimpleRiscISD::NodeType)Opcode) {
  case SimpleRiscISD::FIRST_NUMBER:
    break;
  case SimpleRiscISD::RET:
    return "SimpleRiscISD::RET";
  case SimpleRiscISD::CALL:
    return "SimpleRiscISD::CALL";
  case SimpleRiscISD::CMP:
    return "SimpleRiscISD::CMP";
  case SimpleRiscISD::BR_CC:
    return "SimpleRiscISD::BR_CC";
  case SimpleRiscISD::Wrapper:
    return "SimpleRiscISD::Wrapper";
  }
  return nullptr;
}

SDValue SimpleRiscTargetLowering::LowerOperation(SDValue Op,
                                                 SelectionDAG &DAG) const {
  switch (Op.getOpcode()) {
  default: {
    std::string Msg = "Unimplemented operation: ";
    Msg += Op.getNode()->getOperationName(&DAG);
    report_fatal_error(StringRef(Msg));
    break;
  }
  case ISD::BRCOND:
    return LowerBRCOND(Op, DAG);
  case ISD::SELECT:
    return LowerSELECT(Op, DAG);
  case ISD::GlobalAddress:
    return LowerGlobalAddress(Op, DAG);
  case ISD::ExternalSymbol:
    return LowerExternalSymbol(Op, DAG);
  }
}

//===----------------------------------------------------------------------===//
// Lower BRCOND - Conditional Branch
//===----------------------------------------------------------------------===//
SDValue SimpleRiscTargetLowering::LowerBRCOND(SDValue Op,
                                              SelectionDAG &DAG) const {
  SDValue Chain = Op.getOperand(0);
  SDValue Cond = Op.getOperand(1);
  SDValue Dest = Op.getOperand(2);
  SDLoc DL(Op);

  // If the condition is a comparison (setcc), lower it specially
  if (Cond.getOpcode() == ISD::SETCC) {
    SDValue LHS = Cond.getOperand(0);
    SDValue RHS = Cond.getOperand(1);
    ISD::CondCode CC = cast<CondCodeSDNode>(Cond.getOperand(2))->get();

    // Emit CMP instruction to set FLAGS register
    SDValue Cmp = DAG.getNode(SimpleRiscISD::CMP, DL, MVT::Glue, LHS, RHS);

    // Emit BR_CC instruction that reads FLAGS
    return DAG.getNode(SimpleRiscISD::BR_CC, DL, MVT::Other, Chain, 
                       DAG.getConstant(CC, DL, MVT::i32), Dest, Cmp);
  }

  // For other conditions, we need to compare against zero
  // brcond Cond, Dest  =>  cmp Cond, 0; bne Dest
  SDValue Zero = DAG.getConstant(0, DL, MVT::i32);
  SDValue Cmp = DAG.getNode(SimpleRiscISD::CMP, DL, MVT::Glue, Cond, Zero);
  
  return DAG.getNode(SimpleRiscISD::BR_CC, DL, MVT::Other, Chain,
                     DAG.getConstant(ISD::SETNE, DL, MVT::i32), Dest, Cmp);
}

//===----------------------------------------------------------------------===//
// Lower SETCC - Set Condition Code
//===----------------------------------------------------------------------===//
SDValue SimpleRiscTargetLowering::LowerSETCC(SDValue Op,
                                             SelectionDAG &DAG) const {
  SDValue LHS = Op.getOperand(0);
  SDValue RHS = Op.getOperand(1);
  ISD::CondCode CC = cast<CondCodeSDNode>(Op.getOperand(2))->get();
  SDLoc DL(Op);

  // Emit CMP to set FLAGS
  SDValue Cmp = DAG.getNode(SimpleRiscISD::CMP, DL, MVT::Glue, LHS, RHS);

  // SETCC should produce 0 or 1 based on the condition
  // For simplicity, we'll use a SELECT_CC-like approach
  // This creates: result = (LHS cc RHS) ? 1 : 0
  
  SDValue One = DAG.getConstant(1, DL, MVT::i32);
  SDValue Zero = DAG.getConstant(0, DL, MVT::i32);
  
  // Create a SELECT node that will be expanded
  // SELECT (setcc LHS, RHS, CC), 1, 0
  SDValue SetCC = DAG.getNode(ISD::SELECT, DL, MVT::i32,
                              Op, One, Zero);
  
  return SetCC;
}

//===----------------------------------------------------------------------===//
// Lower SELECT - Conditional Select
//===----------------------------------------------------------------------===//
SDValue SimpleRiscTargetLowering::LowerSELECT(SDValue Op,
                                              SelectionDAG &DAG) const {
  // SELECT gets expanded to branches
  // Return SDValue() to let LLVM's default expansion handle it
  // This will create: if (cond) return trueVal; else return falseVal;
  return SDValue();  // Let LLVM expand to branches
}

//===----------------------------------------------------------------------===//
// Lower GlobalAddress
//===----------------------------------------------------------------------===//
SDValue SimpleRiscTargetLowering::LowerGlobalAddress(SDValue Op,
                                                     SelectionDAG &DAG) const {
  SDLoc DL(Op);
  const GlobalValue *GV = cast<GlobalAddressSDNode>(Op)->getGlobal();
  int64_t Offset = cast<GlobalAddressSDNode>(Op)->getOffset();

  // Create a wrapper node for the global address
  SDValue TargetAddr = DAG.getTargetGlobalAddress(GV, DL, MVT::i32, Offset);
  return DAG.getNode(SimpleRiscISD::Wrapper, DL, MVT::i32, TargetAddr);
}

//===----------------------------------------------------------------------===//
// Lower ExternalSymbol
//===----------------------------------------------------------------------===//
SDValue SimpleRiscTargetLowering::LowerExternalSymbol(SDValue Op,
                                                      SelectionDAG &DAG) const {
  SDLoc DL(Op);
  const char *Sym = cast<ExternalSymbolSDNode>(Op)->getSymbol();

  SDValue TargetSym = DAG.getTargetExternalSymbol(Sym, MVT::i32);
  return DAG.getNode(SimpleRiscISD::Wrapper, DL, MVT::i32, TargetSym);
}

//===----------------------------------------------------------------------===//
// Formal Arguments Lowering
//===----------------------------------------------------------------------===//
SDValue SimpleRiscTargetLowering::LowerFormalArguments(
    SDValue Chain, CallingConv::ID CallConv, bool IsVarArg,
    const SmallVectorImpl<ISD::InputArg> &Ins, const SDLoc &DL,
    SelectionDAG &DAG, SmallVectorImpl<SDValue> &InVals) const {

  MachineFunction &MF = DAG.getMachineFunction();
  MachineFrameInfo &MFI = MF.getFrameInfo();

  // Analyze incoming arguments according to calling convention
  SmallVector<CCValAssign, 16> ArgLocs;
  CCState CCInfo(CallConv, IsVarArg, MF, ArgLocs, *DAG.getContext());
  CCInfo.AnalyzeFormalArguments(Ins, CC_SimpleRisc32);

  for (unsigned i = 0, e = ArgLocs.size(); i != e; ++i) {
    CCValAssign &VA = ArgLocs[i];
    
    if (VA.isRegLoc()) {
      // Argument passed in register
      EVT RegVT = VA.getLocVT();
      const TargetRegisterClass *RC = &SimpleRisc::GPRRegClass;
      Register VReg = MF.getRegInfo().createVirtualRegister(RC);
      MF.getRegInfo().addLiveIn(VA.getLocReg(), VReg);
      SDValue ArgValue = DAG.getCopyFromReg(Chain, DL, VReg, RegVT);
      InVals.push_back(ArgValue);
    } else {
      // Argument passed on stack
      assert(VA.isMemLoc() && "Expected memory location");
      
      int FI = MFI.CreateFixedObject(4, VA.getLocMemOffset(), true);
      SDValue FIPtr = DAG.getFrameIndex(FI, MVT::i32);
      SDValue Load = DAG.getLoad(VA.getValVT(), DL, Chain, FIPtr,
                                  MachinePointerInfo::getFixedStack(MF, FI));
      InVals.push_back(Load);
    }
  }

  return Chain;
}

//===----------------------------------------------------------------------===//
// Return Lowering
//===----------------------------------------------------------------------===//
SDValue SimpleRiscTargetLowering::LowerReturn(
    SDValue Chain, CallingConv::ID CallConv, bool IsVarArg,
    const SmallVectorImpl<ISD::OutputArg> &Outs,
    const SmallVectorImpl<SDValue> &OutVals, const SDLoc &DL,
    SelectionDAG &DAG) const {

  // Analyze return values according to calling convention
  SmallVector<CCValAssign, 16> RVLocs;
  CCState CCInfo(CallConv, IsVarArg, DAG.getMachineFunction(), RVLocs,
                 *DAG.getContext());
  CCInfo.AnalyzeReturn(Outs, RetCC_SimpleRisc32);

  SDValue Flag;
  SmallVector<SDValue, 4> RetOps(1, Chain);

  // Copy the result values into the output registers
  for (unsigned i = 0, e = RVLocs.size(); i != e; ++i) {
    CCValAssign &VA = RVLocs[i];
    assert(VA.isRegLoc() && "Can only return in registers!");

    Chain = DAG.getCopyToReg(Chain, DL, VA.getLocReg(), OutVals[i], Flag);
    Flag = Chain.getValue(1);
    RetOps.push_back(DAG.getRegister(VA.getLocReg(), VA.getLocVT()));
  }

  RetOps[0] = Chain;  // Update chain

  if (Flag.getNode())
    RetOps.push_back(Flag);

  return DAG.getNode(SimpleRiscISD::RET, DL, MVT::Other, RetOps);
}

//===----------------------------------------------------------------------===//
// Call Lowering
//===----------------------------------------------------------------------===//
SDValue SimpleRiscTargetLowering::LowerCall(
    TargetLowering::CallLoweringInfo &CLI,
    SmallVectorImpl<SDValue> &InVals) const {

  SelectionDAG &DAG = CLI.DAG;
  SDLoc &DL = CLI.DL;
  SmallVectorImpl<ISD::OutputArg> &Outs = CLI.Outs;
  SmallVectorImpl<SDValue> &OutVals = CLI.OutVals;
  SmallVectorImpl<ISD::InputArg> &Ins = CLI.Ins;
  SDValue Chain = CLI.Chain;
  SDValue Callee = CLI.Callee;
  CallingConv::ID CallConv = CLI.CallConv;
  bool IsVarArg = CLI.IsVarArg;

  MachineFunction &MF = DAG.getMachineFunction();

  // Analyze outgoing arguments according to calling convention
  SmallVector<CCValAssign, 16> ArgLocs;
  CCState CCInfo(CallConv, IsVarArg, MF, ArgLocs, *DAG.getContext());
  CCInfo.AnalyzeCallOperands(Outs, CC_SimpleRisc32);

  // Get the size of the outgoing arguments stack space
  unsigned NumBytes = CCInfo.getStackSize();

  Chain = DAG.getCALLSEQ_START(Chain, NumBytes, 0, DL);

  SmallVector<std::pair<Register, SDValue>, 4> RegsToPass;
  SmallVector<SDValue, 8> MemOpChains;

  // Walk through the arguments and prepare them
  for (unsigned i = 0, e = ArgLocs.size(); i != e; ++i) {
    CCValAssign &VA = ArgLocs[i];
    SDValue Arg = OutVals[i];

    if (VA.isRegLoc()) {
      // Argument goes in a register
      RegsToPass.push_back(std::make_pair(VA.getLocReg(), Arg));
    } else {
      // Argument goes on the stack
      assert(VA.isMemLoc() && "Expected memory location");
      
      SDValue PtrOff = DAG.getIntPtrConstant(VA.getLocMemOffset(), DL);
      SDValue StackPtr = DAG.getRegister(SimpleRisc::R14, MVT::i32);
      PtrOff = DAG.getNode(ISD::ADD, DL, MVT::i32, StackPtr, PtrOff);
      
      MemOpChains.push_back(
          DAG.getStore(Chain, DL, Arg, PtrOff, MachinePointerInfo()));
    }
  }

  // Emit all stores, make sure they occur before the call
  if (!MemOpChains.empty())
    Chain = DAG.getNode(ISD::TokenFactor, DL, MVT::Other, MemOpChains);

  // Build a sequence of copy-to-reg nodes chained together with token chain
  SDValue InFlag;
  for (auto &Reg : RegsToPass) {
    Chain = DAG.getCopyToReg(Chain, DL, Reg.first, Reg.second, InFlag);
    InFlag = Chain.getValue(1);
  }

  // If the callee is a GlobalAddress node, turn it into a TargetGlobalAddress
  if (GlobalAddressSDNode *G = dyn_cast<GlobalAddressSDNode>(Callee))
    Callee = DAG.getTargetGlobalAddress(G->getGlobal(), DL, MVT::i32);
  else if (ExternalSymbolSDNode *E = dyn_cast<ExternalSymbolSDNode>(Callee))
    Callee = DAG.getTargetExternalSymbol(E->getSymbol(), MVT::i32);

  // Build the operand list for the call instruction
  SmallVector<SDValue, 8> Ops;
  Ops.push_back(Chain);
  Ops.push_back(Callee);

  // Add argument registers to the end of the list
  for (auto &Reg : RegsToPass)
    Ops.push_back(DAG.getRegister(Reg.first, Reg.second.getValueType()));

  // Add a register mask operand representing the call-preserved registers
  const TargetRegisterInfo *TRI = Subtarget.getRegisterInfo();
  const uint32_t *Mask = TRI->getCallPreservedMask(MF, CallConv);
  assert(Mask && "Missing call preserved mask for calling convention");
  Ops.push_back(DAG.getRegisterMask(Mask));

  if (InFlag.getNode())
    Ops.push_back(InFlag);

  SDVTList NodeTys = DAG.getVTList(MVT::Other, MVT::Glue);
  Chain = DAG.getNode(SimpleRiscISD::CALL, DL, NodeTys, Ops);
  InFlag = Chain.getValue(1);

  Chain = DAG.getCALLSEQ_END(Chain, NumBytes, 0, InFlag, DL);
  InFlag = Chain.getValue(1);

  // Handle return values
  SmallVector<CCValAssign, 16> RVLocs;
  CCState RetCCInfo(CallConv, IsVarArg, MF, RVLocs, *DAG.getContext());
  RetCCInfo.AnalyzeCallResult(Ins, RetCC_SimpleRisc32);

  // Copy returned values from registers
  for (unsigned i = 0; i != RVLocs.size(); ++i) {
    Chain = DAG.getCopyFromReg(Chain, DL, RVLocs[i].getLocReg(),
                                RVLocs[i].getValVT(), InFlag)
                .getValue(1);
    InFlag = Chain.getValue(2);
    InVals.push_back(Chain.getValue(0));
  }

  return Chain;
}
