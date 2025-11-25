//===-- SimpleRiscMCAsmInfo.cpp - SimpleRisc Asm Properties --------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This file contains the declarations of the SimpleRiscMCAsmInfo properties.
//
//===----------------------------------------------------------------------===//

#include "SimpleRiscMCAsmInfo.h"
#include "llvm/TargetParser/Triple.h"

using namespace llvm;

void SimpleRiscMCAsmInfo::anchor() {}

SimpleRiscMCAsmInfo::SimpleRiscMCAsmInfo(const Triple &TT) {
  // Basic properties
  IsLittleEndian = true;
  
  // Comment string
  CommentString = "#";
  
  // Alignment
  CalleeSaveStackSlotSize = 4;
  
  // Code alignment
  CodePointerSize = 4;
  
  // Use .align directive with power of 2
  AlignmentIsInBytes = false;
  
  // Data directives
  Data8bitsDirective = "\t.byte\t";
  Data16bitsDirective = "\t.half\t";
  Data32bitsDirective = "\t.word\t";
  Data64bitsDirective = "\t.dword\t";
  
  // Zero directive
  ZeroDirective = "\t.space\t";
  
  // Use standard ELF sections
  SupportsDebugInformation = true;
  
  // Exception handling
  ExceptionsType = ExceptionHandling::DwarfCFI;
  
  // Use @ for type directive
  // Example: .type foo, @function
  // This is standard for ELF
}
