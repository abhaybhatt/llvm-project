export interface Example {
  name: string;
  description: string;
  code: string;
  initialRegisters?: { [key: string]: number };
  expectedOutput?: string;
}

export const examples: Example[] = [
  {
    name: "Hello World",
    description: "Simple MOV instruction - moves value 42 into R0",
    code: `# Hello World - First Program
mov r0, 42
ret`,
    expectedOutput: "R0 = 42"
  },
  {
    name: "Addition",
    description: "Add two numbers using MOV and ADD",
    code: `# Addition Example
mov r0, 5
mov r1, 3
add r2, r0, r1
ret`,
    expectedOutput: "R2 = 8"
  },
  {
    name: "Fibonacci",
    description: "Calculate Fibonacci sequence: F(6) with initial values 1, 1",
    code: `# Fibonacci Sequence
# Initial: R0=1, R1=1
add r0, r0, r1    # f2 = 1 + 1 = 2
add r1, r1, r0    # f3 = 1 + 2 = 3
add r0, r0, r1    # f4 = 2 + 3 = 5
add r1, r1, r0    # f5 = 3 + 5 = 8
add r0, r0, r1    # f6 = 5 + 8 = 13
ret`,
    initialRegisters: { r0: 1, r1: 1 },
    expectedOutput: "R0 = 13 (6th Fibonacci number)"
  },
  {
    name: "Polynomial",
    description: "Evaluate ax² + bx + c with a=2, x=3, b=4, c=5",
    code: `# Polynomial: ax² + bx + c
# a=2 (r0), x=3 (r1), b=4 (r2), c=5 (r3)
mul r2, r2, r1    # bx = 4 * 3 = 12
mul r1, r1, r1    # x² = 3 * 3 = 9
mul r0, r0, r1    # ax² = 2 * 9 = 18
add r0, r0, r2    # ax² + bx = 18 + 12 = 30
add r0, r0, r3    # ax² + bx + c = 30 + 5 = 35
ret`,
    initialRegisters: { r0: 2, r1: 3, r2: 4, r3: 5 },
    expectedOutput: "R0 = 35"
  },
  {
    name: "Power of 2",
    description: "Calculate 3⁴ using repeated squaring",
    code: `# Power: x⁴
# x = 3 (r0)
mul r0, r0, r0    # x² = 3 * 3 = 9
mul r0, r0, r0    # x⁴ = 9 * 9 = 81
ret`,
    initialRegisters: { r0: 3 },
    expectedOutput: "R0 = 81"
  },
  {
    name: "Byte Extract",
    description: "Extract byte from 32-bit word using shifts and mask",
    code: `# Extract byte 1 from value
# value = 0x12345678 (r0), byte_num = 1 (r1)
lsl r1, r1, 3     # shift_amount = byte_num * 8 = 8
lsr r0, r0, r1    # shift right by 8 = 0x00123456
and r0, r0, 255   # mask with 0xFF = 0x56
ret`,
    initialRegisters: { r0: 0x12345678, r1: 1 },
    expectedOutput: "R0 = 0x56 (86)"
  },
  {
    name: "State Machine",
    description: "4-state sequential processing pipeline",
    code: `# State Machine Simulation
# Input: r0 = 5

state0:
  add r0, r0, 1    # State 0: increment
  b state1

state1:
  lsl r0, r0, 1    # State 1: multiply by 2
  b state2

state2:
  add r0, r0, 10   # State 2: add 10
  b state3

state3:
  sub r0, r0, 3    # State 3: subtract 3
  ret`,
    initialRegisters: { r0: 5 },
    expectedOutput: "R0 = 19"
  },
  {
    name: "Bitwise Operations",
    description: "Demonstrate AND, OR, XOR, NOT operations",
    code: `# Bitwise Operations
mov r0, 0xFF      # r0 = 255
mov r1, 0x0F      # r1 = 15
and r2, r0, r1    # r2 = 255 & 15 = 15
or r3, r0, r1     # r3 = 255 | 15 = 255
xor r4, r0, r1    # r4 = 255 ^ 15 = 240
not r5, r1        # r5 = ~15
ret`,
    expectedOutput: "R2=15, R3=255, R4=240"
  }
];

export function getExample(name: string): Example | undefined {
  return examples.find(ex => ex.name === name);
}

export function getExampleNames(): string[] {
  return examples.map(ex => ex.name);
}
