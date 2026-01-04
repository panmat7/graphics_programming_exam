add_executable(Lab3 
    main.cpp
)

# Link Lab2 against the required libraries
target_link_libraries(Lab3 PRIVATE 
    glfw
    glad
    glm
    GeometricTools
    Rendering
    GLFWApplication
    
)

# Include directories where headers are located
target_include_directories(Lab3 PRIVATE 
    ${CMAKE_SOURCE_DIR}/labs/lab3 
    ${CMAKE_SOURCE_DIR}/framework/Rendering
)
