file(GLOB sources CONFIGURE_DEPENDS
    */*.hpp */*.cpp "*/Platform/${CMAKE_SYSTEM_NAME}/*.cpp"
    */*/*.hpp */*/*.cpp "*/*/Platform/${CMAKE_SYSTEM_NAME}/*.cpp"
)

add_library(MCPP.Bedrock SHARED ${sources})
target_include_directories(MCPP.Bedrock PRIVATE "${CMAKE_SOURCE_DIR}")
set_target_properties(MCPP.Bedrock PROPERTIES
    CXX_VISIBILITY_PRESET hidden
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/Bedrock"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/Bedrock"
)

if(MSVC)
    target_compile_options(MCPP.Bedrock PRIVATE -wd5030)
endif()