add_subdirectory("dom")

include_directories(${CMAKE_SOURCE_DIR}/sphinx)

if ("${CMAKE_CXX_COMPILER_ID}" STREQUAL "GNU")
   add_compile_options (-fdiagnostics-color=always)
elseif ("${CMAKE_CXX_COMPILER_ID}" STREQUAL "Clang")
   add_compile_options (-fcolor-diagnostics)
endif ()
add_library(html parser.cpp)
target_link_libraries(html dom)
