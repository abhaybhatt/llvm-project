//===----------------------------------------------------------------------===//
// Register definitions
//===----------------------------------------------------------------------===//

// Registers are identified with 4-bit ID numbers (0-15)
class SimpleRiscReg<bits<4> Enc, string n, list<string> alt = []> : Register<n> {
  let HWEncoding{3-0} = Enc;
  let Namespace = "SimpleRisc";
  let AltNames = alt;
}

// Define alternate name index for special registers
let Namespace = "SimpleRisc" in {
  def ABIRegAltName : RegAltNameIndex;
}

//===----------------------------------------------------------------------===//
// General Purpose Registers (GPR)
//===----------------------------------------------------------------------===//

// r0-r13: General purpose registers
// r14: Stack pointer (sp)
// r15: Return address register (ra)

let RegAltNameIndices = [ABIRegAltName] in {
  // General purpose registers r0-r13
  foreach i = 0-13 in {
    def R#i : SimpleRiscReg<i, "r"#i>, DwarfRegNum<[i]>;
  }
  
  // Special registers with aliases
  def R14 : SimpleRiscReg<14, "r14", ["sp"]>, DwarfRegNum<[14]>;  // Stack Pointer
  def R15 : SimpleRiscReg<15, "r15", ["ra"]>, DwarfRegNum<[15]>;  // Return Address
}

// Create aliases for special registers
def SP : SimpleRiscReg<14, "sp">, DwarfRegAlias<R14>;
def RA : SimpleRiscReg<15, "ra">, DwarfRegAlias<R15>;

//===----------------------------------------------------------------------===//
// Internal Flags Register (not visible to programmer)
//===----------------------------------------------------------------------===//

// FLAGS register contains E (equal) and GT (greater than) fields
// This is used internally for condition codes
// Use encoding 16 (outside the 0-15 range of normal registers)
def FLAGS : SimpleRiscReg<16, "flags">;

//===----------------------------------------------------------------------===//
// Register Classes
//===----------------------------------------------------------------------===//

// GPR: General Purpose Register class (32-bit registers)
// Contains all 16 registers (r0-r15)
// Allocation order: prefer general purpose registers first, then special registers
def GPR : RegisterClass<"SimpleRisc", [i32], 32, (add
    // General purpose registers (r0-r13) - most preferred
    (sequence "R%u", 0, 13),
    // Stack pointer (r14/sp) - less preferred
    R14, SP,
    // Return address (r15/ra) - least preferred
    R15, RA
)>;

// CCR: Condition Code Register class
// Contains the internal FLAGS register
def CCR : RegisterClass<"SimpleRisc", [i32], 32, (add FLAGS)> {
  let CopyCost = -1;      // Don't allow copying of flags register
  let isAllocatable = 0;  // Not allocatable by register allocator
}
