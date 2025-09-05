cmake_minimum_required(VERSION 3.13)
project(noise_filter_tests)

# Make tests optional for now
option(BUILD_TESTS "Build the tests" OFF)

if(BUILD_TESTS)
    # Find testing framework (using Catch2 as example)
    find_package(Catch2 QUIET)

    if(Catch2_FOUND)
        # Enable testing
        enable_testing()
        
        # Test source files
        set(TEST_SOURCES
            test_noise_filter.cpp
        )
        
        # Create test executable
        add_executable(${PROJECT_NAME} ${TEST_SOURCES})
        
        # Link libraries
        target_link_libraries(${PROJECT_NAME} PRIVATE
            Catch2::Catch2WithMain
        )
        
        # Include directories
        target_include_directories(${PROJECT_NAME} PRIVATE
            "../NoiseFilterPlugin/include"
            "../NoiseFilterPlugin/src"
        )
        
        # Add tests to CTest
        include(CTest)
        include(Catch)
        catch_discover_tests(${PROJECT_NAME})
        
        message(STATUS "Tests enabled - Catch2 found")
    else()
        message(STATUS "Tests disabled - Catch2 not found")
    endif()
else()
    message(STATUS "Tests disabled - BUILD_TESTS=OFF")
endif()

# Always create a dummy target for compatibility
if(NOT TARGET ${PROJECT_NAME})
    add_custom_target(${PROJECT_NAME}
        COMMAND ${CMAKE_COMMAND} -E echo "Tests not built - enable with -DBUILD_TESTS=ON"
    )
endif()
