find_package(Threads REQUIRED)
add_library(gtest STATIC ../third_party/gtest/gtest-all.cc)
target_include_directories(gtest SYSTEM PUBLIC ../third_party/gtest)
target_compile_definitions(gtest PUBLIC GTEST_HAS_TR1_TUPLE=0)
target_link_libraries(gtest PUBLIC Threads::Threads)

add_executable(cluster_tests main.cpp test_queue.cpp test_cluster.cpp test_generator.cpp)
target_link_libraries(cluster_tests PRIVATE cluster_model gtest)

include(GoogleTest)
gtest_discover_tests(cluster_tests)
