add_llvm_component_library(LLVMSimpleRiscInfo
  SimpleRiscTargetInfo.cpp

  LINK_COMPONENTS
  MC
  Support

  ADD_TO_COMPONENT
  SimpleRisc
  )