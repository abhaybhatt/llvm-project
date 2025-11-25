; RUN: llc -march=simplerisc < %s | FileCheck %s

; Test frame setup and teardown

define i32 @simple_function(i32 %a) {
; CHECK-LABEL: simple_function:
; CHECK-NOT: addi r14, r14
; CHECK: ret
entry:
  ret i32 %a
}

define i32 @function_with_call(i32 %a) {
; CHECK-LABEL: function_with_call:
; CHECK: addi r14, r14, -{{[0-9]+}}
; CHECK: st r15, [r14
; CHECK: call
; CHECK: ld r15, [r14
; CHECK: addi r14, r14, {{[0-9]+}}
; CHECK: ret
entry:
  %result = call i32 @external_func(i32 %a, i32 %a)
  ret i32 %result
}

declare i32 @external_func(i32, i32)

define i32 @function_with_locals(i32 %a) {
; CHECK-LABEL: function_with_locals:
; CHECK: addi r14, r14, -{{[0-9]+}}
; CHECK: st {{r[0-9]+}}, [r14
; CHECK: ld {{r[0-9]+}}, [r14
; CHECK: addi r14, r14, {{[0-9]+}}
entry:
  %local1 = alloca i32
  %local2 = alloca i32
  %local3 = alloca i32
  store i32 %a, ptr %local1
  store i32 10, ptr %local2
  store i32 20, ptr %local3
  %v1 = load i32, ptr %local1
  %v2 = load i32, ptr %local2
  %v3 = load i32, ptr %local3
  %sum1 = add i32 %v1, %v2
  %sum2 = add i32 %sum1, %v3
  ret i32 %sum2
}
