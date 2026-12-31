cmake_minimum_required(VERSION 3.31)

project(MCPP LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/Binaries")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/Binaries")

include(CMake/CompilerOptions.cmake)
include(CMake/AddModule.cmake)

file(GLOB modules CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/MCPP.*/CMakeLists.txt")

foreach(module IN LISTS modules)
    cmake_path(GET module PARENT_PATH directory)
    add_subdirectory("${directory}")
endforeach()