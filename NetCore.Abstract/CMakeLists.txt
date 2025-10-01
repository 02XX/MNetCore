find_path(BEXT_DI_INCLUDE_DIRS "boost/di.hpp")
add_library(NetCore.Abstract INTERFACE)
target_include_directories(NetCore.Abstract INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include ${BEXT_DI_INCLUDE_DIRS})