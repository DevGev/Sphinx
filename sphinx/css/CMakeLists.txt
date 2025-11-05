set(SOURCES
    rule.cpp
    stylesheet.cpp
    parser.cpp
)

include_directories(${CMAKE_SOURCE_DIR}/sphinx)
if ("${CMAKE_CXX_COMPILER_ID}" STREQUAL "GNU")
   add_compile_options (-fdiagnostics-color=always)
elseif ("${CMAKE_CXX_COMPILER_ID}" STREQUAL "Clang")
   add_compile_options (-fcolor-diagnostics)
endif ()
add_library(css ${SOURCES})
