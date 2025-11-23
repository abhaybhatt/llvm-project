//===-- SimpleRiscCallingConv.td - Calling Convention Rules -----*- tblgen -*-===//
//
// This file defines calling convention rules for the SimpleRisc target.
//
// Calling convention summary:
//   - R0–R3:  argument registers
//   - R0:     return register
//   - Args beyond 4 are passed on stack
//   - Stack is 4-byte aligned
//   - Callee-saved registers: R4–R13, R14 (SP), R15 (RA)
//   - Caller-saved: R0–R3
//
//===----------------------------------------------------------------------===//

//===----------------------------------------------------------------------===//
// SimpleRisc Argument Calling Convention
//===----------------------------------------------------------------------===//

def CC_SimpleRisc32 : CallingConv<[
  // Promote i8/i16 arguments to i32
  CCIfType<[i8, i16], CCPromoteToType<i32>>,

  // First 4 integer arguments go in registers R0-R3
  CCIfType<[i32], CCAssignToReg<[R0, R1, R2, R3]>>,

  // Remaining arguments go on the stack, 4-byte aligned
  CCIfType<[i32], CCAssignToStack<4, 4>>
]>;

//===----------------------------------------------------------------------===//
// SimpleRisc Return Value Calling Convention
//===----------------------------------------------------------------------===//

def RetCC_SimpleRisc32 : CallingConv<[
  // Promote i8/i16 return values to i32
  CCIfType<[i8, i16], CCPromoteToType<i32>>,

  // i32 return value goes in R0
  CCIfType<[i32], CCAssignToReg<[R0]>>
]>;

//===----------------------------------------------------------------------===//
// Callee-Saved Registers
//===----------------------------------------------------------------------===//
// Registers that must be preserved across function calls (callee saves them):
//   - R4-R13: General purpose callee-saved registers
//   - R14 (SP): Stack pointer (always preserved)
//   - R15 (RA): Return address (always preserved)

def CSR_SimpleRisc : CalleeSavedRegs<(add R14, R15, (sequence "R%u", 4, 13))>;

//===----------------------------------------------------------------------===//
// Caller-Saved Registers (Volatile Registers)
//===----------------------------------------------------------------------===//
// Registers that can be clobbered by function calls (caller must save them):
//   - R0-R3: Argument/return registers (volatile across calls)
//
// Note: These are implicitly caller-saved because they're NOT in CSR_SimpleRisc

