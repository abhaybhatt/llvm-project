# Data-Lock Implementation

## Overview

The pipeline uses **Data-Lock** to handle RAW (Read-After-Write) hazards. This ensures instructions cannot leave the OF/ID stage until they have received correct data from the register file.

## Data-Lock Condition

**Rule:** An instruction cannot leave the OF (Instruction Decode) stage unless it has received the correct data from the register file.

### What This Means:

1. **Stall IF and OF stages** - Both stages freeze
2. **Insert NOP in EX stage** - Bubble passes from OF to EX
3. **Rest of pipeline continues** - EX, MEM, WB stages keep executing
4. **Wait for data** - Stall until producer writes back

## How It Works

### Normal Operation (No Hazard)

```
Cycle | IF  | ID  | EX  | MEM | WB
------|-----|-----|-----|-----|-----
  0   | I0  |  -  |  -  |  -  |  -
  1   | I1  | I0  |  -  |  -  |  -
  2   | I2  | I1  | I0  |  -  |  -
  3   | I3  | I2  | I1  | I0  |  -
  4   |  -  | I3  | I2  | I1  | I0
```

### With RAW Hazard (Data-Lock)

```assembly
add r0, r1, r2    # I0: writes to r0
add r3, r0, r4    # I1: reads from r0 ← RAW HAZARD!
```

```
Cycle | IF  | ID  | EX  | MEM | WB  | Notes
------|-----|-----|-----|-----|-----|------------------
  0   | I0  |  -  |  -  |  -  |  -  | I0 fetched
  1   | I1  | I0  |  -  |  -  |  -  | I1 fetched, I0 decodes
  2   | I1* | I1* | I0  |  -  |  -  | STALL! I1 needs r0
      |     |     | ↑   |     |     | Bubble inserted here
  3   | I1* | I1* | BUB | I0  |  -  | Still stalled
  4   | I1* | I1* | BUB | BUB | I0  | I0 reaches WB
  5   | I2  | I1  | BUB | BUB | BUB | I1 can proceed now!
```

**Legend:**
- `I1*` = Instruction I1 stalled (shown in yellow)
- `BUB` = Bubble/NOP (shown in red)

## Implementation Details

### Stage Behavior During Stall

**IF Stage (Instruction Fetch):**
- ❌ Cannot fetch new instruction
- ✅ Keeps current instruction
- 🟡 Marked as STALLED

**ID Stage (Instruction Decode):**
- ❌ Cannot proceed to EX
- ✅ Stays in ID stage
- 🟡 Marked as STALLED
- 🔍 Checks for data availability

**EX Stage (Execute):**
- 🔴 Receives BUBBLE (NOP)
- ⚫ No operation performed
- ➡️ Bubble propagates forward

**MEM & WB Stages:**
- ✅ Continue normally
- ✅ Complete previous instructions
- ✅ Eventually resolve hazard

### Hazard Detection

**When instruction is in ID stage:**
1. Check all active instructions in pipeline
2. Find if any writes to register we need to read
3. Check if writer has reached WB stage
4. If not in WB yet → **STALL**
5. If in WB → **PROCEED**

### Hazard Resolution

**Stall continues until:**
- Producer instruction reaches WB stage
- Data is written to register file
- Consumer can safely read the data

**Then:**
- IF and ID stages resume
- Stalled instruction proceeds to EX
- Normal pipeline flow resumes

## Visual Indicators

### In Pipeline Grid:

**🟢 Green Cell** - Normal instruction executing
```
┌─────────┐
│   I0    │
│   ADD   │
└─────────┘
```

**🟡 Yellow Cell** - Stalled instruction (Data-Lock)
```
┌─────────┐
│   I1    │
│ADD(STALL)│
└─────────┘
```

**🔴 Red Cell** - Bubble (NOP inserted)
```
┌─────────┐
│ BUBBLE  │
│   NOP   │
└─────────┘
```

**⚫ Gray Cell** - Empty stage
```
┌─────────┐
│    -    │
│         │
└─────────┘
```

## Example: Fibonacci Sequence

```assembly
# Initial: R0=1, R1=1
add r0, r0, r1    # I0: r0 = 1 + 1 = 2
add r1, r1, r0    # I1: r1 = 1 + 2 = 3 (RAW on r0!)
add r0, r0, r1    # I2: r0 = 2 + 3 = 5 (RAW on r1!)
ret               # I3: return
```

### Pipeline Execution:

```
C  | IF  | ID  | EX  | MEM | WB  | Hazard Status
---|-----|-----|-----|-----|-----|------------------
0  | I0  |  -  |  -  |  -  |  -  | -
1  | I1  | I0  |  -  |  -  |  -  | -
2  | I1* | I1* | I0  |  -  |  -  | I1 waits for I0.r0
3  | I1* | I1* | BUB | I0  |  -  | Still waiting
4  | I1* | I1* | BUB | BUB | I0  | I0 writes r0
5  | I2  | I1  | BUB | BUB | BUB | I1 proceeds
6  | I2* | I2* | I1  | BUB | BUB | I2 waits for I1.r1
7  | I2* | I2* | BUB | I1  | BUB | Still waiting
8  | I2* | I2* | BUB | BUB | I1  | I1 writes r1
9  | I3  | I2  | BUB | BUB | BUB | I2 proceeds
10 |  -  | I3  | I2  | BUB | BUB | -
11 |  -  |  -  | I3  | I2  | BUB | -
12 |  -  |  -  |  -  | I3  | I2  | -
13 |  -  |  -  |  -  |  -  | I3  | Done!
```

**Total Cycles:** 13
**RAW Hazards:** 2 (I0→I1, I1→I2)
**Bubbles Inserted:** 6

## Performance Impact

### Ideal Pipeline (No Hazards):
- 4 instructions
- 4 + 4 = 8 cycles (fill + drain)
- **CPI = 2.0**

### With Data-Lock (Hazards):
- 4 instructions
- 13 cycles
- **CPI = 3.25**

### Performance Loss:
- **62.5% more cycles** due to stalls
- Each hazard adds ~3 bubble cycles
- Shows importance of instruction scheduling

## Advantages of Data-Lock

✅ **Simple to implement** - Clear stall condition
✅ **Correct execution** - Always gets right data
✅ **Easy to visualize** - Stalls are visible
✅ **Educational** - Shows hazard impact clearly

## Disadvantages

❌ **Performance penalty** - Stalls waste cycles
❌ **No forwarding** - Waits for full WB
❌ **Pipeline bubbles** - Reduced throughput

## Future Enhancements

### Possible Improvements:

1. **Data Forwarding (Bypassing)**
   - Forward data from EX/MEM to ID
   - Reduce stall cycles
   - Improve CPI

2. **Out-of-Order Execution**
   - Execute independent instructions
   - Fill bubble slots
   - Better resource utilization

3. **Compiler Optimization**
   - Instruction scheduling
   - Insert independent instructions
   - Reduce RAW hazards

## Comparison with Other Approaches

### Data-Lock (Current):
- Stall at ID stage
- Insert bubbles in EX
- Wait for WB

### Data Forwarding:
- Bypass from EX/MEM
- Reduce stalls
- More complex hardware

### Scoreboarding:
- Track instruction status
- Dynamic scheduling
- Out-of-order execution

---

**The Data-Lock approach ensures correctness while clearly showing the performance cost of data hazards!** 🎓
