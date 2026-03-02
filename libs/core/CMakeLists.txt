add_library(core STATIC src/core.cpp)
add_library(${PROJECT_NAME}::core ALIAS core)

target_include_directories(core PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

find_package(fmt CONFIG REQUIRED)
target_compile_definitions(core PRIVATE
    PROJECT_VERSION="${CMAKE_PROJECT_VERSION}"
    PROJECT_NAME="${CMAKE_PROJECT_NAME}"
    PROJECT_DESCRIPTION="${CMAKE_PROJECT_DESCRIPTION}"
)

target_link_libraries(core PRIVATE fmt::fmt)

set_project_warnings(core)
