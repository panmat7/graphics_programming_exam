project(GLFWApplication)

add_library(${PROJECT_NAME} 
    GLFWApplication.cpp
)

# Create an alias for the library
add_library(Framework::GLFWApplication ALIAS GLFWApplication)

# Include directories for headers
target_include_directories(GLFWApplication PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Link against external libraries
target_link_libraries(GLFWApplication PUBLIC glfw glad)
