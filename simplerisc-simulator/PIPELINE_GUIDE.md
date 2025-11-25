# Pipeline Visualization Guide

## Overview

The SimpleRisc simulator now includes a **5-stage pipeline visualization** with **RAW hazard detection** and automatic bubble insertion.

## Pipeline Stages

The pipeline follows the classic 5-stage RISC design:

1. **IF** - Instruction Fetch
2. **ID** - Instruction Decode  
3. **EX** - Execute
4. **MEM** - Memory Access
5. **WB** - Write Back

## How It Works

### Pipeline Grid

The visualization shows a grid where:
- **Rows** = Pipeline stages (IF, ID, EX, MEM, WB)
- **Columns** = Clock cycles (C0, C1, C2, ...)
- **Cells** = Instructions in each stage at each cycle

### Instruction Flow

1. Instruction enters IF stage in cycle N
2. Moves to ID stage in cycle N+1
3. Moves to EX stage in cycle N+2
4. Moves to MEM stage in cycle N+3
5. Moves to WB stage in cycle N+4
6. Leaves pipeline after WB

### RAW Hazard Detection

**Read-After-Write (RAW) Hazard** occurs when:
- Instruction I1 writes to register R
- Instruction I2 (later) reads from register R
- I2 tries to read before I1 has written back

**Example:**
```assembly
add r0, r1, r2    # I0: writes to r0
add r3, r0, r4    # I1: reads from r0 ← RAW HAZARD!
```

### Hazard Resolution

When a RAW hazard is detected:
1. **Stall** the consumer instruction
2. **Insert BUBBLE** (NOP) in the pipeline
3. Wait until producer reaches WB stage
4. Then allow consumer to proceed

### Visual Indicators

**In the Grid:**
- 🟢 **Green cells** = Normal instruction
- 🔴 **Red cells** = Bubble (stall/NOP)
- ⚫ **Empty cells** = No instruction

**Hazard Summary:**
- Shows all detected RAW hazards
- Lists producer → consumer pairs
- Shows which register caused hazard
- Indicates if hazard is resolved

## How to Use

### Step 1: Load Code
1. Select an example or write assembly code
2. Click **"Load"** button

### Step 2: Run Pipeline Simulation
1. Click **"🔄 Run Pipeline"** button
2. Pipeline visualization appears below

### Step 3: Analyze Results

**Look at the Grid:**
- See how instructions flow through stages
- Identify where bubbles are inserted
- Track instruction progress cycle-by-cycle

**Check Hazard Summary:**
- See all RAW hazards detected
- Understand which instructions conflict
- Verify hazards are resolved

**View Statistics:**
- Total Cycles = How long execution took
- RAW Hazards = Number of hazards detected
- Bubbles Inserted = Performance penalty

## Example: Fibonacci with Hazards

```assembly
# Initial: R0=1, R1=1
add r0, r0, r1    # I0: r0 = 1 + 1 = 2
add r1, r1, r0    # I1: r1 = 1 + 2 = 3 (RAW on r0!)
add r0, r0, r1    # I2: r0 = 2 + 3 = 5 (RAW on r1!)
ret
```

### Pipeline Execution:

```
Cycle | IF  | ID  | EX  | MEM | WB
------|-----|-----|-----|-----|-----
  0   | I0  |  -  |  -  |  -  |  -
  1   | I1  | I0  |  -  |  -  |  -
  2   | BUB | I1  | I0  |  -  |  -   ← Bubble! I1 waits for I0
  3   | BUB | BUB | I1  | I0  |  -   ← More bubbles
  4   | BUB | BUB | BUB | I1  | I0   ← I0 reaches WB
  5   | I2  | BUB | BUB | BUB | I1   ← I1 can proceed
  6   | I3  | I2  | BUB | BUB | BUB
  ...
```

**Hazards Detected:**
- I0 → I1 (Register: R0) at Cycle 2
- I1 → I2 (Register: R1) at Cycle 5

## Performance Analysis

### Ideal CPI (Cycles Per Instruction)
- With perfect pipelining: **CPI = 1**
- Each instruction completes every cycle

### With Hazards
- Bubbles increase cycle count
- **CPI > 1** due to stalls
- Performance penalty visible in stats

### Metrics Shown:
1. **Total Cycles** - Actual execution time
2. **RAW Hazards** - Number of dependencies
3. **Bubbles Inserted** - Stall cycles added

## Educational Value

### For Students:
- ✅ Visualize pipeline operation
- ✅ Understand hazard detection
- ✅ See impact of data dependencies
- ✅ Learn about performance penalties

### For Thesis:
- ✅ Demonstrates advanced architecture concepts
- ✅ Shows compiler-hardware interaction
- ✅ Provides quantitative analysis
- ✅ Professional visualization tool

## Future Enhancements

Possible additions:
- [ ] Forwarding paths (bypass network)
- [ ] Branch prediction
- [ ] Control hazards
- [ ] WAR and WAW hazards
- [ ] Structural hazards
- [ ] Performance graphs

## Technical Details

### Implementation:
- **Language:** TypeScript
- **Algorithm:** Cycle-by-cycle simulation
- **Hazard Detection:** Register dependency analysis
- **Resolution:** Stall insertion (bubble injection)

### Files:
- `src/core/pipeline.ts` - Pipeline simulator
- `src/components/PipelineView.tsx` - Visualization
- `src/types/pipeline.ts` - Type definitions

---

**The pipeline visualization makes complex CPU architecture concepts easy to understand!** 🚀
