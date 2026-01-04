add_executable(Lab2 
    main.cpp
)

# Link Lab2 against the required libraries
target_link_libraries(Lab2 PRIVATE 
    glfw
    glad
    GeometricTools
    Rendering
    GLFWApplication
)

# Include directories where headers are located
target_include_directories(Lab2 PRIVATE 
    ${CMAKE_SOURCE_DIR}/labs/lab2 
    ${CMAKE_SOURCE_DIR}/framework/Rendering
)
