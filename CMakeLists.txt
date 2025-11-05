cmake_minimum_required(VERSION 3.6)
project(sphinx)

set(CMAKE_CXX_STANDARD 20)

add_subdirectory("sphinx/renderer")
add_subdirectory("sphinx/layout")
add_subdirectory("sphinx/html")
add_subdirectory("sphinx/css")

find_package(X11 REQUIRED)
find_package(Freetype REQUIRED)

link_libraries(${X11_LIBRARIES} ${X11_Xinerama_LIB})
include_directories(${X11_INCLUDE_DIR} ${X11_Xinerama_INCLUDE_PATH})
include_directories(/usr/include/freetype2)
include_directories(sphinx)

SET(CMAKE_EXE_LINKER_FLAGS "-lX11 -lfontconfig -lXft")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if ("${CMAKE_CXX_COMPILER_ID}" STREQUAL "GNU")
   add_compile_options (-fdiagnostics-color=always)
elseif ("${CMAKE_CXX_COMPILER_ID}" STREQUAL "Clang")
   add_compile_options (-fcolor-diagnostics)
endif ()

set(SOURCE_FILES sphinx/sphinx.cpp)
add_executable(sphinx-web ${SOURCE_FILES})
target_link_libraries(sphinx-web html css layout renderer)
