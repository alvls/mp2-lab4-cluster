# CMake generated Testfile for 
# Source directory: C:/Users/PersikMarkiz/mp2-lab4-cluster
# Build directory: C:/Users/PersikMarkiz/mp2-lab4-cluster/out/build/x64-Debug
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(ClusterTests "C:/Users/PersikMarkiz/mp2-lab4-cluster/out/build/x64-Debug/run_tests.exe")
set_tests_properties(ClusterTests PROPERTIES  _BACKTRACE_TRIPLES "C:/Users/PersikMarkiz/mp2-lab4-cluster/CMakeLists.txt;20;add_test;C:/Users/PersikMarkiz/mp2-lab4-cluster/CMakeLists.txt;0;")
subdirs("gtest")
