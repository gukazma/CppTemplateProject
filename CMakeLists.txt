cmake_minimum_required(VERSION 3.21)
project(CPPTemplateProject VERSION 0.1.0 DESCRIPTION "A modular C++ project template" LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Put DLLs next to executables on Windows
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

include(cmake/CompilerWarnings.cmake)
include(cmake/Sanitizers.cmake)

option(BUILD_SHARED_LIBS "Build shared libraries" ON)
option(BUILD_TESTING "Build tests" ON)
option(BUILD_APPS "Build applications" ON)

add_subdirectory(libs)

if(BUILD_APPS)
    add_subdirectory(apps)
endif()

if(BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()

include(cmake/InstallRules.cmake)
