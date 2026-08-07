# Test executable: links against gtest_main, which provides a ready-made
# main() that auto-discovers and runs every TEST() case in this binary.
add_executable(nimbusdb_tests sanity_test.cpp)
target_link_libraries(nimbusdb_tests PRIVATE gtest_main)

# GoogleTest's CMake helper module: gtest_discover_tests() registers each
# individual TEST() case as its own CTest test, so `ctest` output shows
# per-test results instead of one giant pass/fail for the whole binary.
include(GoogleTest)
gtest_discover_tests(nimbusdb_tests)
