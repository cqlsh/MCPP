cmake_minimum_required(VERSION 3.31)

project(MCPP LANGUAGES CXX)

include(CMake/CompilerOptions.cmake)
include(CMake/AddModule.cmake)

file(GLOB modules CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/MCPP.*/CMakeLists.txt")

foreach(module IN LISTS modules)
    cmake_path(GET module PARENT_PATH directory)
    add_subdirectory("${directory}")
endforeach()