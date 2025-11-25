# Getting Started with SimpleRisc Simulator

## Quick Start

### 1. Start the Simulator

```bash
cd /home/isagi/isagi/llvm/llvm-project/simplerisc-simulator
npm run dev
```

The simulator will open at: http://localhost:3000

### 2. Try the Examples

1. Click the "Select Example" dropdown
2. Choose "Fibonacci"
3. Click "Load" button
4. Click "Step" button repeatedly
5. Watch the registers change!

## What You Have

A complete educational ecosystem for SimpleRisc:

1. **LLVM Backend** - Compiles C to SimpleRisc assembly
2. **Web Simulator** - Visualizes execution step-by-step

## Available Examples

1. Hello World - Simple MOV instruction
2. Addition - Basic arithmetic
3. Fibonacci - Calculate F(6) = 13
4. Polynomial - Evaluate ax² + bx + c
5. Power - Calculate x⁴
6. Byte Extract - Bit manipulation
7. State Machine - 4-state pipeline
8. Bitwise Ops - AND, OR, XOR, NOT

## Controls

- **Load** - Parse the assembly code
- **Step** - Execute one instruction
- **Run** - Execute until RET
- **Reset** - Reset registers and PC

## Compile Your Own Code

```bash
# Go to LLVM build directory
cd /home/isagi/isagi/llvm/llvm-project/build

# Compile LLVM IR to SimpleRisc assembly
./bin/llc -march=simplerisc < /tmp/your_code.ll

# Copy the assembly output
# Paste it into the simulator
# Run it!
```

## For Your Thesis Demo

### Demo Flow

1. Show the LLVM Backend files
2. Compile some code with llc
3. Open the simulator
4. Load and execute the assembly
5. Show register changes in real-time

### Talking Points

- Built a complete LLVM backend for SimpleRisc
- Created an educational simulator for visualization
- Demonstrates the complete compilation pipeline
- Interactive tool for teaching computer architecture

## Success!

You now have:
- Working LLVM backend
- Functional simulator
- 8 example programs
- Complete toolchain
- Ready for thesis demo!

---

**Ready to start?**

```bash
npm run dev
```

Then open http://localhost:3000
