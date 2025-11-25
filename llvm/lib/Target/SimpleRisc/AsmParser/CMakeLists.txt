# CMakeLists.txt for SimpleRisc AsmParser

add_llvm_component_library(LLVMSimpleRiscAsmParser
  SimpleRiscAsmParser.cpp

  LINK_COMPONENTS
  MC
  MCParser
  SimpleRiscDesc
  SimpleRiscInfo
  Support

  ADD_TO_COMPONENT
  SimpleRisc
  )
