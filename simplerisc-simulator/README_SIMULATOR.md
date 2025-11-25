# SimpleRisc Simulator

An educational web-based simulator for the SimpleRisc architecture with 5-stage pipeline visualization.

## 🚀 Quick Start

```bash
# Install dependencies
npm install

# Start development server
npm run dev

# Build for production
npm run build
```

The simulator will open at `http://localhost:3000`

## 📋 Features

### ✅ Current Features (MVP)
- **Assembly Parser** - Parses SimpleRisc assembly code
- **Execution Engine** - Step-by-step or continuous execution
- **Register View** - Real-time register state (hex + decimal)
- **Code Editor** - Syntax-highlighted assembly editor
- **Example Programs** - 8 built-in examples
- **Control Panel** - Load, Step, Run, Reset controls

### 🎯 Supported Instructions

#### Arithmetic
- `ADD dest, src1, src2` - Addition
- `SUB dest, src1, src2` - Subtraction
- `MUL dest, src1, src2` - Multiplication

#### Bitwise
- `AND dest, src1, src2` - Bitwise AND
- `OR dest, src1, src2` - Bitwise OR
- `XOR dest, src1, src2` - Bitwise XOR
- `NOT dest, src` - Bitwise NOT

#### Shift
- `LSL dest, src, amount` - Logical Shift Left
- `LSR dest, src, amount` - Logical Shift Right
- `ASR dest, src, amount` - Arithmetic Shift Right

#### Move
- `MOV dest, src/immediate` - Move value

#### Control
- `B label` - Unconditional branch
- `RET` - Return (end execution)

#### Compare
- `CMP src1, src2` - Compare (sets FLAGS)

## 📚 Built-in Examples

1. **Hello World** - Simple MOV instruction
2. **Addition** - Basic arithmetic
3. **Fibonacci** - Fibonacci sequence (F6 = 13)
4. **Polynomial** - Evaluate ax² + bx + c
5. **Power of 2** - Calculate x⁴
6. **Byte Extract** - Bit manipulation
7. **State Machine** - 4-state pipeline simulation
8. **Bitwise Operations** - AND, OR, XOR, NOT demo

## 🎓 Usage

### Load an Example
1. Click "Select Example" dropdown
2. Choose an example
3. Click "Load" to parse the code

### Execute Code
- **Step** - Execute one instruction
- **Run** - Execute until RET
- **Reset** - Reset registers and PC

### Write Your Own Code
1. Edit the assembly code in the text area
2. Click "Load" to parse
3. Use Step/Run to execute

## 🏗️ Project Structure

```
src/
├── components/     # React components (future)
├── core/          # Simulator engine
│   ├── parser.ts  # Assembly parser
│   └── vm.ts      # Virtual machine
├── examples/      # Built-in examples
├── types/         # TypeScript types
└── App.tsx        # Main application
```

## 🔧 Technical Stack

- **React 18** - UI framework
- **TypeScript** - Type safety
- **Vite** - Build tool
- **Tailwind CSS** - Styling

## 🎯 Roadmap

### Phase 2: Enhanced Features
- [ ] Execution timeline/history
- [ ] Memory view
- [ ] Speed control
- [ ] Breakpoints
- [ ] Export execution trace

### Phase 3: Pipeline Visualization
- [ ] 5-stage pipeline diagram
- [ ] Hazard detection (RAW, WAR, WAW)
- [ ] Forwarding visualization
- [ ] Stall/bubble animation
- [ ] Performance metrics (CPI)

### Phase 4: Advanced Features
- [ ] Control flow graph
- [ ] Branch prediction
- [ ] Multiple execution modes
- [ ] Quiz/learning mode

## 🎓 Educational Use

This simulator is designed for teaching:
- Computer architecture fundamentals
- RISC instruction sets
- Pipeline concepts
- Hazard detection and resolution
- Assembly programming

## 📝 Example Code

```assembly
# Fibonacci Example
# Calculate F(6) with initial values 1, 1

add r0, r0, r1    # f2 = 1 + 1 = 2
add r1, r1, r0    # f3 = 1 + 2 = 3
add r0, r0, r1    # f4 = 2 + 3 = 5
add r1, r1, r0    # f5 = 3 + 5 = 8
add r0, r0, r1    # f6 = 5 + 8 = 13
ret

# Result: R0 = 13
```

## 🐛 Known Limitations

- No memory operations (LD/ST) yet
- No conditional branches (BEQ, BNE, etc.)
- No function calls
- Pipeline visualization not implemented yet

## 📄 License

Part of the SimpleRisc LLVM Backend Thesis Project

## 🤝 Contributing

This is a thesis project. Suggestions and improvements welcome!

---

**Created for educational purposes as part of LLVM backend development**
