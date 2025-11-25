; RUN: llc -march=simplerisc < %s | FileCheck %s

; Test function calls and calling convention

declare i32 @external_func(i32, i32)

define i32 @test_call_simple(i32 %a, i32 %b) {
; CHECK-LABEL: test_call_simple:
; CHECK: call external_func
entry:
  %result = call i32 @external_func(i32 %a, i32 %b)
  ret i32 %result
}

define i32 @test_call_many_args(i32 %a, i32 %b, i32 %c, i32 %d, i32 %e, i32 %f, i32 %g, i32 %h) {
; CHECK-LABEL: test_call_many_args:
; CHECK: add r0, r0, r1
; CHECK: add r0, r0, r2
; CHECK: add r0, r0, r3
; CHECK: add r0, r0, r4
; CHECK: add r0, r0, r5
; CHECK: add r0, r0, r6
; CHECK: add r0, r0, r7
entry:
  %sum1 = add i32 %a, %b
  %sum2 = add i32 %sum1, %c
  %sum3 = add i32 %sum2, %d
  %sum4 = add i32 %sum3, %e
  %sum5 = add i32 %sum4, %f
  %sum6 = add i32 %sum5, %g
  %sum7 = add i32 %sum6, %h
  ret i32 %sum7
}

define i32 @test_recursive(i32 %n) {
; CHECK-LABEL: test_recursive:
; CHECK: addi r14, r14, -{{[0-9]+}}
; CHECK: st r15, [r14
; CHECK: call test_recursive
; CHECK: ld r15, [r14
; CHECK: addi r14, r14, {{[0-9]+}}
; CHECK: ret
entry:
  %cmp = icmp eq i32 %n, 0
  br i1 %cmp, label %base, label %recurse

base:
  ret i32 1

recurse:
  %n1 = sub i32 %n, 1
  %result = call i32 @test_recursive(i32 %n1)
  %final = add i32 %result, %n
  ret i32 %final
}

define i32 @callee_saved_test(i32 %a) {
; CHECK-LABEL: callee_saved_test:
; CHECK: addi r14, r14, -{{[0-9]+}}
; CHECK: st r8, [r14
; CHECK: ld r8, [r14
; CHECK: addi r14, r14, {{[0-9]+}}
entry:
  %b = add i32 %a, 1
  %c = add i32 %b, 2
  %d = add i32 %c, 3
  %e = add i32 %d, 4
  %f = add i32 %e, 5
  %g = add i32 %f, 6
  ret i32 %g
}
