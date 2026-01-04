# Define the executable
add_executable(Lab4 
    main.cpp
)

# Link Lab4 against the required libraries
target_link_libraries(Lab4 PRIVATE 
    glfw
    glad
    glm
    GeometricTools
    Rendering
    GLFWApplication
)

# Include directories where headers are located
target_include_directories(Lab4 PRIVATE 
    ${CMAKE_SOURCE_DIR}/labs/lab4 
    ${CMAKE_SOURCE_DIR}/framework/Rendering
)

# Post-build commands to copy textures to the build tree
add_custom_command(
  TARGET Lab4 POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy
  ${CMAKE_CURRENT_SOURCE_DIR}/resources/textures/cube_texture.png
  ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/resources/textures/cube_texture.png
)

add_custom_command(
  TARGET Lab4 POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy
  ${CMAKE_CURRENT_SOURCE_DIR}/resources/textures/floor_texture.png
  ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/resources/textures/floor_texture.png
)

# Add a compile definition for the textures directory path
target_compile_definitions(Lab4 PRIVATE
  TEXTURES_DIR="${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/resources/textures/"
  STB_IMAGE_IMPLEMENTATION
  STB_IMAGE_STATIC
)
