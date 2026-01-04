add_executable(HelloWorld main.cpp)
target_link_libraries(HelloWorld PRIVATE glfw)
target_link_libraries(HelloWorld PRIVATE glad)
target_link_libraries(HelloWorld PRIVATE GeometricTools)