#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <cmath>
#include "GeometricTools.h"
#include "Shader.h"
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "VertexArray.h"
#include "BufferLayout.h"
#include "RenderCommands.h"

// Variables for rotation
float rotationX = 0.0f;
float rotationY = 0.0f;

void processInput(GLFWwindow* window) {
    // Adjust rotation with arrow keys
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
        rotationX -= 0.01f;
    }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
        rotationX += 0.01f;
    }
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
        rotationY -= 0.01f;
    }
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
        rotationY += 0.01f;
    }
}

int main(int argc, char** argv) {
    // Vertex shader source code for the chessboard
    const std::string vertexShaderSrc = R"(
    #version 430 core

    layout(location = 0) in vec2 position;
    uniform mat4 u_projection;
    uniform mat4 u_view;
    uniform mat4 u_model;

    out vec2 coords;

    void main()
    {
        gl_Position = u_projection * u_view * u_model * vec4(position, 0, 1);
        coords = position;
    }
    )";

    // Fragment shader source code for the chessboard
    const std::string fragmentShaderSrc = R"(
    #version 430 core

    in vec2 coords;

    out vec4 TileColor;

    void main()
    {
        int row = int(floor((coords.y + 1.0) / 2.0 * 8));
        int col = int(floor((coords.x + 1.0) / 2.0 * 8));

        // Calculate if the current square is black or white
        if ((row + col) % 2 == 0) {
            TileColor = vec4(1.0, 1.0, 1.0, 1.0); // White color
        } else {
            TileColor = vec4(0.0, 0.0, 0.0, 1.0); // Black color
        }
    }
    )";

    // Vertex shader source code for the cube
    const std::string cubeVertexShaderSrc = R"(
    #version 430 core

    layout(location = 0) in vec3 position;
    uniform mat4 u_projection;
    uniform mat4 u_view;
    uniform mat4 u_model;

    void main()
    {
        gl_Position = u_projection * u_view * u_model * vec4(position, 1.0);
    }
    )";

    // Fragment shader source code for the cube
    const std::string cubeFragmentShaderSrc = R"(
    #version 430 core

    uniform vec4 u_color; // New uniform for color

    out vec4 FragColor;

    void main()
    {
        FragColor = u_color; // Use the uniform color for the cube
    }
    )";

    // Initialize GLFW and OpenGL context
    if (!glfwInit()) {
        std::cout << "Failed to initialize GLFW" << std::endl;
        return EXIT_FAILURE;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    
    GLFWwindow* window = glfwCreateWindow(800, 600, "Chessboard Floor", nullptr, nullptr);
    glfwMakeContextCurrent(window);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

    // Enable depth testing
    glEnable(GL_DEPTH_TEST);

    // Set up the chessboard data
    VertexArray vertexArrayGrid;
    auto gridVertices = GeometricTools::UnitGridGeometry2D<8, 8>(); // 8x8 grid for chessboard
    auto gridIndices = GeometricTools::UnitGridTopologyTriangles<8, 8>();
    
    BufferLayout layoutGrid = { {ShaderDataType::Float2, "position"} };
    VertexBuffer vertexBufferGrid(gridVertices.data(), gridVertices.size() * sizeof(float));
    vertexArrayGrid.AddBuffer(vertexBufferGrid, layoutGrid);

    IndexBuffer indexBufferGrid(gridIndices.data(), gridIndices.size());

    // Load shaders for chessboard
    Shader shader(vertexShaderSrc, fragmentShaderSrc);
    shader.Bind();

    // Load shaders for cube
    Shader cubeShader(cubeVertexShaderSrc, cubeFragmentShaderSrc);

    // Set up the cube data
    VertexArray vertexArrayCube;
    VertexBuffer vertexBufferCube(GeometricTools::UnitCubeVertices.data(), GeometricTools::UnitCubeVertices.size() * sizeof(float));
    BufferLayout layoutCube = { {ShaderDataType::Float3, "position"} };
    vertexArrayCube.AddBuffer(vertexBufferCube, layoutCube);

    IndexBuffer indexBufferCube(GeometricTools::UnitCubeIndices.data(), GeometricTools::UnitCubeIndices.size());

    // Create projection, view, and model matrices
    glm::mat4 projectionMatrix = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f); // FOV, aspect ratio, near, far
    glm::mat4 viewMatrix = glm::lookAt(
        glm::vec3(0.0f, 3.0f, 10.0f),  // Camera position closer
        glm::vec3(0.0f, 0.0f, 0.0f),  // Target position
        glm::vec3(0.0f, 1.0f, 0.0f)   // Up vector
    );
    
    RenderCommands::SetClearColor(1.0f, 1.0f, 1.0f, 1.0f); // Set background color

    // Main render loop
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        processInput(window); // Update rotations based on user input

        glm::mat4 chessboardModelMatrix = glm::mat4(1.0f); // Identity matrix
        chessboardModelMatrix = glm::scale(chessboardModelMatrix, glm::vec3(5.0f)); // Scale
        chessboardModelMatrix = glm::rotate(chessboardModelMatrix, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f)); // Rotate to lie on XZ plane

        // Update the cube model matrix with rotations
        glm::mat4 cubeModelMatrix = glm::mat4(1.0f);
        cubeModelMatrix = glm::translate(cubeModelMatrix, glm::vec3(0.0f, 2.0f, 0.0f)); // Position cube above the chessboard
        cubeModelMatrix = glm::rotate(cubeModelMatrix, rotationX, glm::vec3(1.0f, 0.0f, 0.0f)); // Rotate along X-axis
        cubeModelMatrix = glm::rotate(cubeModelMatrix, rotationY, glm::vec3(0.0f, 1.0f, 0.0f)); // Rotate along Y-axis

        RenderCommands::Clear(); // Clear the screen

        // Render chessboard grid
        shader.Bind();
        shader.setUniformMat4f("u_projection", projectionMatrix);
        shader.setUniformMat4f("u_view", viewMatrix);
        shader.setUniformMat4f("u_model", chessboardModelMatrix);

        vertexArrayGrid.Bind();
        indexBufferGrid.Bind();
        RenderCommands::SetSolidMode(); // Render in solid mode
        RenderCommands::DrawIndexed(indexBufferGrid.GetCount()); // Draw chessboard

        // Render the cube in solid mode
        cubeShader.Bind();
        cubeShader.setUniformMat4f("u_projection", projectionMatrix);
        cubeShader.setUniformMat4f("u_view", viewMatrix);
        cubeShader.setUniformMat4f("u_model", cubeModelMatrix);
        cubeShader.setUniform4f("u_color", 0.0f, 1.0f, 0.0f, 1.0f); // Green for solid mode

        vertexArrayCube.Bind();
        indexBufferCube.Bind();
        RenderCommands::SetSolidMode(); // Solid mode
        RenderCommands::DrawIndexed(indexBufferCube.GetCount()); // Draw cube

        // Render the cube in wireframe mode
        cubeShader.setUniform4f("u_color", 0.0f, 0.0f, 0.0f, 1.0f); // Black for wireframe mode

        RenderCommands::SetWireframeMode(); // Wireframe mode
        RenderCommands::DrawIndexed(indexBufferCube.GetCount()); // Draw cube in wireframe mode

        glfwSwapBuffers(window); // Swap buffers
    }

    // Cleanup resources
    glfwTerminate();
    return 0;
}
