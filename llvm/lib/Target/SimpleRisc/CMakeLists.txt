# CMakeLists.txt for SimpleRisc target

add_llvm_component_group(SimpleRisc)

set(LLVM_TARGET_DEFINITIONS SimpleRisc.td)

# Generate register info
tablegen(LLVM SimpleRiscGenRegisterInfo.inc -gen-register-info)

# Generate instruction info
tablegen(LLVM SimpleRiscGenInstrInfo.inc -gen-instr-info)

# Generate assembly writer
tablegen(LLVM SimpleRiscGenAsmWriter.inc -gen-asm-writer)

# Generate DAG instruction selector
tablegen(LLVM SimpleRiscGenDAGISel.inc -gen-dag-isel)

# Generate calling convention
tablegen(LLVM SimpleRiscGenCallingConv.inc -gen-callingconv)

# Generate subtarget info
tablegen(LLVM SimpleRiscGenSubtargetInfo.inc -gen-subtarget)

# Generate MC code emitter
tablegen(LLVM SimpleRiscGenMCCodeEmitter.inc -gen-emitter)

# Generate assembly matcher
tablegen(LLVM SimpleRiscGenAsmMatcher.inc -gen-asm-matcher)

# Generate disassembler
tablegen(LLVM SimpleRiscGenDisassemblerTables.inc -gen-disassembler)

add_public_tablegen_target(SimpleRiscCommonTableGen)

# Add subdirectories
add_subdirectory(TargetInfo)
add_subdirectory(MCTargetDesc)
add_subdirectory(AsmParser)

# Main target library
add_llvm_target(SimpleRiscCodeGen
  SimpleRiscTargetMachine.cpp
  SimpleRiscSubtarget.cpp
  SimpleRiscInstrInfo.cpp
  SimpleRiscRegisterInfo.cpp
  SimpleRiscISelLowering.cpp
  SimpleRiscFrameLowering.cpp
  SimpleRiscISelDAGToDAG.cpp
  SimpleRiscAsmPrinter.cpp
  SimpleRiscMCInstLower.cpp

  LINK_COMPONENTS
  Analysis
  AsmPrinter
  CodeGen
  Core
  MC
  SimpleRiscDesc
  SimpleRiscInfo
  SelectionDAG
  Support
  Target
  GlobalISel

  ADD_TO_COMPONENT
  SimpleRisc
  )

# Add subdirectories for MCTargetDesc and AsmParser
# (These will need their own CMakeLists.txt files)
