add_executable(utils_tests test_utils.cpp)
find_package(nlohmann_json CONFIG REQUIRED)
target_link_libraries(utils_tests PRIVATE ${CMAKE_PROJECT_NAME}::utils nlohmann_json::nlohmann_json GTest::gtest_main)
gtest_discover_tests(utils_tests)
