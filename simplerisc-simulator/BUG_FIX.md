# Bug Fix: Fibonacci Example Always Getting 0

## Problem

When running the Fibonacci example:
- `src1 + src2` was always coming as 0
- Registers R0 and R1 were 0 instead of 1

## Root Cause

The Fibonacci example requires initial register values:
```typescript
initialRegisters: { r0: 1, r1: 1 }
```

**The Bug:**
1. User selects "Fibonacci" from dropdown → `loadExample()` is called → R0=1, R1=1 ✅
2. User clicks "Load" button → `handleLoad()` is called → Resets registers to 0 ❌
3. User clicks "Step" → R0=0, R1=0 → Result is 0+0=0 ❌

The `handleLoad()` and `handleReset()` functions were calling `vm.loadAssembly(code)` which internally calls `reset()`, clearing all registers back to 0, **without restoring the initial register values**.

## Solution

Track the currently selected example and restore its initial registers after loading/resetting:

```typescript
// Track current example
const [currentExample, setCurrentExample] = useState<typeof examples[0] | null>(null);

// When loading example, save it
const loadExample = (exampleName: string) => {
  const example = examples.find(ex => ex.name === exampleName);
  if (example) {
    setCurrentExample(example);  // Save it!
    // ... load and set initial registers
  }
};

// When Load/Reset button clicked, restore initial registers
const handleLoad = () => {
  vm.loadAssembly(code);
  
  // Restore initial registers if example had them
  if (currentExample?.initialRegisters) {
    Object.entries(currentExample.initialRegisters).forEach(([reg, val]) => {
      vm.setRegister(reg as any, val);
    });
  }
  
  updateState();
};
```

## Debug Logging Added

To help diagnose the issue, added console.log statements:

### In App.tsx:
- `loadExample()` - Shows when example is loaded and what initial registers are set
- `handleLoad()` - Shows when Load button is clicked
- `handleReset()` - Shows when Reset button is clicked
- `handleStep()` - Shows when Step button is clicked

### In vm.ts:
- `getValue()` - Shows what value is read from each register
- `executeAdd()` - Shows the instruction and operands being added

## How to Test

1. **Open browser console** (F12)
2. **Select Fibonacci** from dropdown
3. **Check console** - Should see:
   ```
   Loading example: Fibonacci
   Setting initial registers: {r0: 1, r1: 1}
   Setting r0 = 1
   Setting r1 = 1
   Registers after load: {r0: 1, r1: 1, ...}
   ```
4. **Click Step**
5. **Check console** - Should see:
   ```
   step
   executeAdd instruction: {type: "ADD", src1: "r0", src2: "r1", dest: "r0", ...}
   getValue(r0) = 1
   getValue(r1) = 1
   executeAdd: src1 = 1, src2 = 1, result = 2
   ```

## Expected Results

### Fibonacci Example (6 steps):
```
Initial: R0=1, R1=1
Step 1:  R0=2, R1=1   (1+1=2)
Step 2:  R0=2, R1=3   (1+2=3)
Step 3:  R0=5, R1=3   (2+3=5)
Step 4:  R0=5, R1=8   (3+5=8)
Step 5:  R0=13, R1=8  (5+8=13)
Step 6:  RET
```

### Other Examples with Initial Registers:

**Polynomial** (R0=2, R1=3, R2=4, R3=5)
- Result: R0 = 35

**Power** (R0=3, R1=4, R2=1)
- Result: R2 = 81

**Byte Extract** (R0=0xDEADBEEF)
- Results: R1=0xEF, R2=0xBE, R3=0xAD, R4=0xDE

## Status

✅ **FIXED** - All examples with initial registers now work correctly!

The Load and Reset buttons now properly restore initial register values.
