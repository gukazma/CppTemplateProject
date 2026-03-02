add_library(utils SHARED src/utils.cpp)
add_library(${PROJECT_NAME}::utils ALIAS utils)

include(GenerateExportHeader)
generate_export_header(utils
    EXPORT_FILE_NAME ${CMAKE_CURRENT_BINARY_DIR}/include/utils/utils_export.h
)

target_include_directories(utils
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

find_package(nlohmann_json CONFIG REQUIRED)
target_link_libraries(utils
    PRIVATE ${CMAKE_PROJECT_NAME}::core
    PRIVATE nlohmann_json::nlohmann_json
)

set_project_warnings(utils)
