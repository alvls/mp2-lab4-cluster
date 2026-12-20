cmake_minimum_required(VERSION 3.14)
project(mp2-lab4-cluster LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(cluster main.cpp base/cluster.h base/queue.h)

include(CTest)
if(BUILD_TESTING)
  find_package(Threads REQUIRED)
  add_library(gtest STATIC gtest/gtest-all.cc)
  target_include_directories(gtest PUBLIC gtest)
  target_link_libraries(gtest PUBLIC Threads::Threads)

  add_executable(cluster_test
    base_test/test_main.cpp
    base_test/test_tqueue.cpp
    base_test/test_tcluster.cpp
  )
  target_include_directories(cluster_test PRIVATE base)
  target_link_libraries(cluster_test PRIVATE gtest)

  include(GoogleTest)
  gtest_discover_tests(cluster_test)
endif()
