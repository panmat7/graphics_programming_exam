add_executable(
    Lab5 main.cpp
    lab5.cpp
)

target_link_libraries(Lab5 PRIVATE 
    glfw
    glad
    glm
    GeometricTools
    Rendering
    GLFWApplication
)