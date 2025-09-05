cmake_minimum_required(VERSION 3.13)
project(HelloWorld)

# Find SDR++ installation (one directory up)
set(SDRPP_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../SDRPlusPlus" CACHE PATH "Path to SDR++ source/installation")

# Set up module build
file(GLOB_RECURSE SRC "HelloWorldModule/*.cpp")

# Create the module
add_library(hello_world SHARED ${SRC})

# Set module properties
set_target_properties(hello_world PROPERTIES 
    PREFIX ""
    SUFFIX ".dll"
)

# Include directories - try common locations
target_include_directories(hello_world PRIVATE 
    "${SDRPP_DIR}/core/src"
    "${SDRPP_DIR}/src" 
    "${SDRPP_DIR}/include"
    "${SDRPP_DIR}"
)

# Try to find common dependencies
find_package(PkgConfig QUIET)

# Link libraries - keep it minimal for hello world
if(WIN32)
    target_link_libraries(hello_world PRIVATE
        # Just the basic Windows libraries
    )
else()
    target_link_libraries(hello_world PRIVATE
        # Basic Linux libraries
    )
endif()

# Set C++ standard
set_property(TARGET hello_world PROPERTY CXX_STANDARD 17)

# Output to build directory
set_target_properties(hello_world PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/modules"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/modules"
)

# Build export checker tool
add_executable(check_exports debug/tools/check_exports.cpp)
set_property(TARGET check_exports PROPERTY CXX_STANDARD 17)
set_target_properties(check_exports PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/debug/tools"
)
