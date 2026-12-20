cmake_minimum_required(VERSION 3.10)
project(mp2_lab4_cluster)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_library(cluster_lib src/tcluster.cpp)

add_executable(cluster_app src/main.cpp)
target_link_libraries(cluster_app cluster_lib)

enable_testing()
find_package(GTest QUIET)
if(GTest_FOUND)
    include_directories(${GTEST_INCLUDE_DIRS})
    add_executable(cluster_tests tests/test_cluster.cpp)
    target_link_libraries(cluster_tests cluster_lib ${GTEST_LIBRARIES} pthread)
    add_test(NAME cluster_tests COMMAND cluster_tests)
else()
    message(STATUS "GTest not found — tests will be skipped")
endif()