; RUN: llc -march=simplerisc < %s | FileCheck %s

; Test memory load and store operations

define i32 @test_load(ptr %ptr) {
; CHECK-LABEL: test_load:
; CHECK: ld r0, [r0, 0]
  %val = load i32, ptr %ptr
  ret i32 %val
}

define void @test_store(ptr %ptr, i32 %val) {
; CHECK-LABEL: test_store:
; CHECK: st r1, [r0, 0]
  store i32 %val, ptr %ptr
  ret void
}

define i32 @test_load_offset(ptr %ptr) {
; CHECK-LABEL: test_load_offset:
; CHECK: ld r0, [r0, 16]
  %addr = getelementptr i32, ptr %ptr, i32 4
  %val = load i32, ptr %addr
  ret i32 %val
}

define void @test_store_offset(ptr %ptr, i32 %val) {
; CHECK-LABEL: test_store_offset:
; CHECK: st r1, [r0, 16]
  %addr = getelementptr i32, ptr %ptr, i32 4
  store i32 %val, ptr %addr
  ret void
}

; Test stack allocation
define i32 @test_alloca() {
; CHECK-LABEL: test_alloca:
; CHECK: addi r14, r14, -16
; CHECK: st {{r[0-9]+}}, [r14
; CHECK: ld r0, [r14
; CHECK: addi r14, r14, 16
  %local = alloca i32
  store i32 123, ptr %local
  %val = load i32, ptr %local
  ret i32 %val
}
