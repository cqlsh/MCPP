file(GLOB sources CONFIGURE_DEPENDS *.hpp *.cpp "Platform/${CMAKE_SYSTEM_NAME}/*.cpp")

add_executable(MCPP.Launcher ${sources})
target_include_directories(MCPP.Launcher PRIVATE "${CMAKE_SOURCE_DIR}")