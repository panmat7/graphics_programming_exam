project(Rendering)

# Add library with source files
add_library(${PROJECT_NAME} 
    VertexBuffer.cpp
    IndexBuffer.cpp
    Shader.cpp
    VertexArray.cpp
    TextureManager.cpp
    OrthographicCamera.cpp
    PerspectiveCamera.cpp
)

# Create an alias for the library
add_library(Framework::Rendering ALIAS Rendering)

# Include directories for headers
target_include_directories(Rendering PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Link against external libraries
target_link_libraries(Rendering PUBLIC glfw glad glm stb)
