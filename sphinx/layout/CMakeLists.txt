set(SOURCES
    node.cpp
    box.cpp
)

include_directories(${CMAKE_SOURCE_DIR}/sphinx)
include_directories(${CMAKE_SOURCE_DIR}/sphinx)
include_directories(${X11_INCLUDE_DIR} ${X11_Xinerama_INCLUDE_PATH})
include_directories (/usr/include/freetype2)

if ("${CMAKE_CXX_COMPILER_ID}" STREQUAL "GNU")
   add_compile_options (-fdiagnostics-color=always)
elseif ("${CMAKE_CXX_COMPILER_ID}" STREQUAL "Clang")
   add_compile_options (-fcolor-diagnostics)
endif ()
add_library(layout ${SOURCES})
