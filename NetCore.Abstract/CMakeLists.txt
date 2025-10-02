
find_path(HYPODERMIC_INCLUDE_DIRS "Hypodermic/ActivatedRegistrationInfo.h")
add_library(NetCore.Abstract INTERFACE)
target_include_directories(NetCore.Abstract INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include ${HYPODERMIC_INCLUDE_DIRS})
