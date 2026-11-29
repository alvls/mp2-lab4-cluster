cmake_minimum_required(VERSION 3.10)
project(mp2-lab4-cluster)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include gtest)

add_library(cluster STATIC src/cluster.cpp)

add_library(gtest STATIC gtest/gtest-all.cc)
if(UNIX)
    find_package(Threads REQUIRED)
    target_link_libraries(gtest Threads::Threads)
endif()

add_executable(sample samples/main_cluster.cpp)
target_link_libraries(sample cluster)

add_executable(tests test/test_main.cpp test/test_cluster.cpp)
target_link_libraries(tests cluster gtest)