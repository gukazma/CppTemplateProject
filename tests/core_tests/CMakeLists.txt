add_executable(core_tests test_core.cpp)
target_link_libraries(core_tests PRIVATE ${CMAKE_PROJECT_NAME}::core GTest::gtest_main)
gtest_discover_tests(core_tests)
