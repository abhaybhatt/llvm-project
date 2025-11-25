# Troubleshooting Guide

## Issue: Examples Not Working

### What to Check

1. **Open Browser Console** (F12)
   - Look for JavaScript errors
   - Check for parser errors
   - See if instructions are being parsed correctly

2. **Test Each Example**

#### Hello World (Should work)
```assembly
mov r0, 42
ret
```
Expected: R0 = 42

#### Addition (Should work)
```assembly
mov r0, 5
mov r1, 3
add r2, r0, r1
ret
```
Expected: R2 = 8

#### Fibonacci (Needs initial registers)
```assembly
add r0, r0, r1
add r1, r1, r0
add r0, r0, r1
add r1, r1, r0
add r0, r0, r1
ret
```
Initial: R0=1, R1=1
Expected: R0 = 13

### Common Issues

#### 1. Initial Registers Not Set
**Problem:** Example expects R0=1, R1=1 but they're 0
**Solution:** Make sure to select example from dropdown (not just paste code)

#### 2. Parser Not Recognizing Instructions
**Problem:** Instructions not being parsed
**Check:** Browser console for errors
**Solution:** Verify instruction format matches parser

#### 3. Instructions Not Executing
**Problem:** Step button doesn't do anything
**Check:** 
- Is code loaded? (Click "Load" button)
- Is status "IDLE" or "FINISHED"?
- Check browser console

### Debug Steps

1. **Load Hello World**
   - Select "Hello World" from dropdown
   - Click "Load"
   - Click "Step"
   - Check if R0 becomes 42

2. **Load Addition**
   - Select "Addition" from dropdown
   - Click "Load"
   - Click "Step" 3 times
   - Check if R2 becomes 8

3. **Load Fibonacci**
   - Select "Fibonacci" from dropdown
   - Click "Load"
   - Verify R0=1, R1=1 in register display
   - Click "Step" 5 times
   - Check if R0 becomes 13

### Browser Console Commands

Open console (F12) and try:

```javascript
// Check if VM is loaded
console.log(window);

// Check parsed instructions
// (You'll need to add this to App.tsx for debugging)
```

### Expected Behavior

#### After Loading Example:
- Status: IDLE
- Line: 0
- Cycle: 0
- Registers: Set to initial values (if specified)

#### After Each Step:
- Current line highlighted
- Changed registers flash green
- History shows new entry
- Cycle counter increments

### If Still Not Working

1. **Check Browser Console** - Look for errors
2. **Verify Tailwind CSS** - Is styling working?
3. **Check Network Tab** - Are all files loading?
4. **Try Different Browser** - Chrome/Firefox/Edge

### Quick Test

Paste this into the code editor and click Load, then Step:

```assembly
mov r0, 10
mov r1, 20
add r2, r0, r1
ret
```

Expected result:
- R0 = 10
- R1 = 20
- R2 = 30

If this works, the simulator is functioning correctly!

---

## Reporting Issues

If examples still don't work, note:
1. Which example fails
2. What happens (or doesn't happen)
3. Any console errors
4. Browser and version
