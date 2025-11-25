# RUN: llvm-mc -triple=simplerisc -show-encoding < %s | FileCheck %s

# Test instruction encoding

# Arithmetic instructions
# CHECK: add r0, r1, r2
add r0, r1, r2

# CHECK: addi r0, r1, 42
addi r0, r1, 42

# CHECK: sub r3, r4, r5
sub r3, r4, r5

# CHECK: mul r6, r7, r8
mul r6, r7, r8

# CHECK: div r9, r10, r11
div r9, r10, r11

# Logical instructions
# CHECK: and r0, r1, r2
and r0, r1, r2

# CHECK: or r3, r4, r5
or r3, r4, r5

# CHECK: not r6, r7
not r6, r7

# Shift instructions
# CHECK: lsl r0, r1, r2
lsl r0, r1, r2

# CHECK: lsr r3, r4, r5
lsr r3, r4, r5

# CHECK: asr r6, r7, r8
asr r6, r7, r8

# Memory instructions
# CHECK: ld r0, [r1, 0]
ld r0, [r1, 0]

# CHECK: st r2, [r3, 16]
st r2, [r3, 16]

# Control flow
# CHECK: b
b label

# CHECK: beq
beq label

# CHECK: bgt
bgt label

# CHECK: call
call function

# CHECK: ret
ret

# Move and compare
# CHECK: mov r0, r1
mov r0, r1

# CHECK: cmp r2, r3
cmp r2, r3

label:
  nop

function:
  ret
