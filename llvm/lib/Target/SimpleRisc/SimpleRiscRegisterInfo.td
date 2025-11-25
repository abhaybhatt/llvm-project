//===----------------------------------------------------------------------===//
// Register definitions
//===----------------------------------------------------------------------===//

// Registers are identified with 4-bit ID numbers (0-15)
class SimpleRiscReg<bits<4> Enc, string n, list<string> alt = []> : Register<n> {
  let HWEncoding{3-0} = Enc;
  let Namespace = "SimpleRisc";
  let AltNames = alt;
}

//===----------------------------------------------------------------------===//
// General Purpose Registers (GPR)
//===----------------------------------------------------------------------===//

// r0-r13: General purpose registers
// r14: Stack pointer (sp)
// r15: Return address register (ra)

// All general purpose registers
foreach i = 0-15 in {
  def R#i : SimpleRiscReg<i, "r"#i>, DwarfRegNum<[i]>;
}

//===----------------------------------------------------------------------===//
// Internal Flags Register (not visible to programmer)
//===----------------------------------------------------------------------===//

// FLAGS register contains E (equal) and GT (greater than) fields
// This is used internally for condition codes
// Not encoded in instructions (internal only)
def FLAGS : Register<"flags"> {
  let Namespace = "SimpleRisc";
}

//===----------------------------------------------------------------------===//
// Register Classes
//===----------------------------------------------------------------------===//

// GPR: General Purpose Register class (32-bit registers)
// Contains all 16 registers (r0-r15)
// Allocation order: prefer general purpose registers first, then special registers
def GPR : RegisterClass<"SimpleRisc", [i32], 32, (add
    // General purpose registers (r0-r13) - most preferred
    (sequence "R%u", 0, 13),
    // Stack pointer (r14) - less preferred
    R14,
    // Return address (r15) - least preferred
    R15
)>;

// CCR: Condition Code Register class
// Contains the internal FLAGS register
def CCR : RegisterClass<"SimpleRisc", [i32], 32, (add FLAGS)> {
  let CopyCost = -1;      // Don't allow copying of flags register
  let isAllocatable = 0;  // Not allocatable by register allocator
}
