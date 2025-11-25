# CMakeLists.txt for SimpleRisc MCTargetDesc

# Add parent directory to include path for generated files
include_directories(${CMAKE_CURRENT_BINARY_DIR}/..)

add_llvm_component_library(LLVMSimpleRiscDesc
  SimpleRiscMCTargetDesc.cpp
  SimpleRiscMCAsmInfo.cpp
  SimpleRiscInstPrinter.cpp
  SimpleRiscMCCodeEmitter.cpp
  SimpleRiscAsmBackend.cpp
  SimpleRiscELFObjectWriter.cpp

  LINK_COMPONENTS
  MC
  SimpleRiscInfo
  Support

  ADD_TO_COMPONENT
  SimpleRisc
  )
