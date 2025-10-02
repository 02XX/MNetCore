file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)
find_package(spdlog CONFIG REQUIRED)
find_package(unofficial-http-parser CONFIG REQUIRED)

add_library(NetCore ${SOURCES})

target_include_directories(NetCore 
PUBLIC 
${CMAKE_CURRENT_SOURCE_DIR}/include 
)


target_link_libraries(NetCore 
PUBLIC 
NetCore.Abstract 
spdlog::spdlog
unofficial::http_parser::http_parser
muduo_net muduo_base pthread
)
