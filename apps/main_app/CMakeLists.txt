add_executable(main_app main.cpp)
target_link_libraries(main_app PRIVATE ${CMAKE_PROJECT_NAME}::core ${CMAKE_PROJECT_NAME}::utils)
set_project_warnings(main_app)

install(TARGETS main_app RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
