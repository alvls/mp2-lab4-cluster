cmake_minimum_required(VERSION 3.14)
project(mp2_lab4_cluster LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

include_directories(include)

add_library(cluster_lib src/tcluster.cpp)

add_executable(cluster_app src/main.cpp)
target_link_libraries(cluster_app PRIVATE cluster_lib)

enable_testing()

find_package(GTest QUIET)

if(NOT GTest_FOUND)
    message(STATUS "GTest not found in system, fetching from GitHub...")
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
else()
    message(STATUS "GTest found in system: ${GTest_DIR}")
endif()

add_executable(cluster_tests tests/test_cluster.cpp)
target_link_libraries(cluster_tests PRIVATE
    cluster_lib
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(cluster_tests)

add_custom_target(run_app
    COMMAND cluster_app
    DEPENDS cluster_app
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Running cluster_app..."
)