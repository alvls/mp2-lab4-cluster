cmake_minimum_required(VERSION 3.16)
project(cluster_lab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
  add_compile_options(/utf-8)
endif()

add_library(cluster_model src/cluster.cpp src/generator.cpp)
target_include_directories(cluster_model PUBLIC include)

add_executable(cluster app/main.cpp)
target_link_libraries(cluster PRIVATE cluster_model)
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT cluster)

include(CTest)
if(BUILD_TESTING)
  add_subdirectory(tests)
endif()
