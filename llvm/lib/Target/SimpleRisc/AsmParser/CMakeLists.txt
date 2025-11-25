# CMakeLists.txt for SimpleRisc AsmParser

# Add parent directory to include path for generated files
include_directories(${CMAKE_CURRENT_BINARY_DIR}/..)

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
