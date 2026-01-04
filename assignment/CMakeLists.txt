
# Define the executable
add_executable(Assignment 
    main.cpp
)

# Link Lab4 against the required libraries
target_link_libraries(Assignment PRIVATE 
    glfw
    glad
    glm
    GeometricTools
    Rendering
    GLFWApplication
)


# Include directories where headers are located
target_include_directories(Assignment PRIVATE 
    ${CMAKE_SOURCE_DIR}/assignment
    ${CMAKE_SOURCE_DIR}/framework/Rendering
)

# Post-build commands to copy textures to the build tree
add_custom_command(
  TARGET Assignment POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy
  ${CMAKE_CURRENT_SOURCE_DIR}/resources/textures/cube_texture.png
  ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/resources/textures/cube_texture.png
)

add_custom_command(
  TARGET Assignment POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy
  ${CMAKE_CURRENT_SOURCE_DIR}/resources/textures/floor_texture.png
  ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/resources/textures/floor_texture.png
)

# Add a compile definition for the textures directory path
target_compile_definitions(Assignment PRIVATE
  TEXTURES_DIR="${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/resources/textures/"
  STB_IMAGE_IMPLEMENTATION
  STB_IMAGE_STATIC
)