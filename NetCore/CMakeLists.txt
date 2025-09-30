file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)

find_package(unofficial-http-parser CONFIG REQUIRED)
add_library(MNetCore ${SOURCES})

target_include_directories(MNetCore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(MNetCore PUBLIC muduo_net muduo_base pthread Log UUID)
target_link_libraries(MNetCore PRIVATE unofficial::http_parser::http_parser)
