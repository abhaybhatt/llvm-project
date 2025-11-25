; RUN: llc -march=simplerisc < %s | FileCheck %s

; Test basic arithmetic operations

define i32 @test_add(i32 %a, i32 %b) {
; CHECK-LABEL: test_add:
; CHECK: add r0, r0, r1
  %result = add i32 %a, %b
  ret i32 %result
}

define i32 @test_addi(i32 %a) {
; CHECK-LABEL: test_addi:
; CHECK: addi r0, r0, 42
  %result = add i32 %a, 42
  ret i32 %result
}

define i32 @test_sub(i32 %a, i32 %b) {
; CHECK-LABEL: test_sub:
; CHECK: sub r0, r0, r1
  %result = sub i32 %a, %b
  ret i32 %result
}

define i32 @test_mul(i32 %a, i32 %b) {
; CHECK-LABEL: test_mul:
; CHECK: mul r0, r0, r1
  %result = mul i32 %a, %b
  ret i32 %result
}

define i32 @test_div(i32 %a, i32 %b) {
; CHECK-LABEL: test_div:
; CHECK: div r0, r0, r1
  %result = sdiv i32 %a, %b
  ret i32 %result
}

define i32 @test_and(i32 %a, i32 %b) {
; CHECK-LABEL: test_and:
; CHECK: and r0, r0, r1
  %result = and i32 %a, %b
  ret i32 %result
}

define i32 @test_or(i32 %a, i32 %b) {
; CHECK-LABEL: test_or:
; CHECK: or r0, r0, r1
  %result = or i32 %a, %b
  ret i32 %result
}

define i32 @test_shl(i32 %a, i32 %b) {
; CHECK-LABEL: test_shl:
; CHECK: lsl r0, r0, r1
  %result = shl i32 %a, %b
  ret i32 %result
}

define i32 @test_lshr(i32 %a, i32 %b) {
; CHECK-LABEL: test_lshr:
; CHECK: lsr r0, r0, r1
  %result = lshr i32 %a, %b
  ret i32 %result
}

define i32 @test_ashr(i32 %a, i32 %b) {
; CHECK-LABEL: test_ashr:
; CHECK: asr r0, r0, r1
  %result = ashr i32 %a, %b
  ret i32 %result
}
