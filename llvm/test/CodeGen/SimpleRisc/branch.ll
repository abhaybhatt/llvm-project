; RUN: llc -march=simplerisc < %s | FileCheck %s

; Test branch and control flow

define i32 @test_if_eq(i32 %a, i32 %b) {
; CHECK-LABEL: test_if_eq:
; CHECK: cmp r0, r1
; CHECK: beq
entry:
  %cmp = icmp eq i32 %a, %b
  br i1 %cmp, label %then, label %else

then:
  ret i32 1

else:
  ret i32 0
}

define i32 @test_if_gt(i32 %a, i32 %b) {
; CHECK-LABEL: test_if_gt:
; CHECK: cmp r0, r1
; CHECK: bgt
entry:
  %cmp = icmp sgt i32 %a, %b
  br i1 %cmp, label %then, label %else

then:
  ret i32 1

else:
  ret i32 0
}

define i32 @test_loop(i32 %n) {
; CHECK-LABEL: test_loop:
; CHECK: cmp
; CHECK: beq
; CHECK: b
entry:
  br label %loop

loop:
  %i = phi i32 [ 0, %entry ], [ %next, %loop ]
  %sum = phi i32 [ 0, %entry ], [ %newsum, %loop ]
  %newsum = add i32 %sum, %i
  %next = add i32 %i, 1
  %cmp = icmp eq i32 %next, %n
  br i1 %cmp, label %exit, label %loop

exit:
  ret i32 %sum
}

define i32 @test_select(i32 %a, i32 %b, i32 %c) {
; CHECK-LABEL: test_select:
; CHECK: cmp
; CHECK: beq
entry:
  %cmp = icmp eq i32 %a, %b
  %result = select i1 %cmp, i32 %a, i32 %c
  ret i32 %result
}
