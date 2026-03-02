add_executable(cli_tool main.cpp)
target_link_libraries(cli_tool PRIVATE ${CMAKE_PROJECT_NAME}::core ${CMAKE_PROJECT_NAME}::utils)
set_project_warnings(cli_tool)

install(TARGETS cli_tool RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
