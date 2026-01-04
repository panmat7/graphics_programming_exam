add_executable(Window main.cpp)

target_link_libraries(Window PRIVATE glfw)
target_link_libraries(Window PRIVATE glad)
target_link_libraries(Window PRIVATE GeometricTools)


