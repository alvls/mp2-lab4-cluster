cmake_minimum_required(VERSION 3.14)
project(mp2-lab4-cluster LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include gtest)

add_library(cluster_lib STATIC src/cluster.cpp)

add_executable(sample_cluster samples/sample_cluster.cpp)
target_link_libraries(sample_cluster PRIVATE cluster_lib)

add_subdirectory(gtest)

enable_testing()
add_executable(run_tests test/test_main.cpp test/test_queue.cpp test/test_cluster.cpp)
target_link_libraries(run_tests PRIVATE cluster_lib gtest)

add_test(NAME ClusterTests COMMAND run_tests)
