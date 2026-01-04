#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <cmath>
#include "resources/shaders.h"
#include "GeometricTools.h"
#include "Shader.h"
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "VertexArray.h"
#include "BufferLayout.h"
#include "RenderCommands.h"
#include "TextureManager.h"
#include "OrthographicCamera.h"
#include "PerspectiveCamera.h"

// Variables for rotation
float rotationX = 0.0f;
float rotationY = 0.0f;

// Define a camera variable
Camera* currentCamera;
PerspectiveCamera perspectiveCamera;  // Create a perspective camera instance
OrthographicCamera orthographicCamera; // Create an orthographic camera instance

void processInput(GLFWwindow* window) {
    // Adjust rotation with arrow keys
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
        rotationX -= 0.001f;
    }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
        rotationX += 0.001f;
    }
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
        rotationY -= 0.001f;
    }
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
        rotationY += 0.001f;
    }

    // Switch between cameras with the 'C' key
    if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS) {
        // Toggle between perspective and orthographic camera
        if (currentCamera == &perspectiveCamera) {
            currentCamera = &orthographicCamera;
        } else {
            currentCamera = &perspectiveCamera;
        }
    }
}

int main(int argc, char** argv) {
    // Initialize GLFW
    if (!glfwInit()) {
        std::cout << "Failed to initialize GLFW" << std::endl;
        return EXIT_FAILURE;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    GLFWwindow* window = glfwCreateWindow(800, 600, "Chessboard Floor", nullptr, nullptr);
    if (!window) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return EXIT_FAILURE;
    }
    glfwMakeContextCurrent(window);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

    // Enable depth testing
    glEnable(GL_DEPTH_TEST);

    // Initialize TextureManager and load textures
    TextureManager* textureManager = TextureManager::GetInstance();
    textureManager->LoadTexture2DRGBA("chessboardTexture", TEXTURES_DIR "floor_texture.png", 0);
    textureManager->LoadCubeMapRGBA("cubeTexture", TEXTURES_DIR "cube_texture.png", 1);

    // Set up shaders
    Shader shader(vertexShaderSrc, fragmentShaderSrc);
    Shader cubeShader(cubeVertexShaderSrc, cubeFragmentShaderSrc);
    shader.Bind();
    shader.setUniform1i("chessboardTexture", 0); // Set texture unit for chessboard

    // Set up chessboard and cube vertex array and buffers
    VertexArray vertexArrayGrid;
    auto gridVertices = GeometricTools::UnitGridGeometry2D<8, 8>(); // 8x8 grid for chessboard
    auto gridIndices = GeometricTools::UnitGridTopologyTriangles<8, 8>();

    BufferLayout layoutGrid = {
        {ShaderDataType::Float2, "position"},
        {ShaderDataType::Float2, "texCoords"}
    };
    VertexBuffer vertexBufferGrid(gridVertices.data(), gridVertices.size() * sizeof(float));
    vertexArrayGrid.AddBuffer(vertexBufferGrid, layoutGrid);
    IndexBuffer indexBufferGrid(gridIndices.data(), gridIndices.size());

    VertexArray vertexArrayCube;
    VertexBuffer vertexBufferCube(GeometricTools::UnitCubeVertices.data(), GeometricTools::UnitCubeVertices.size() * sizeof(float));
    
    BufferLayout layoutCube = {
        {ShaderDataType::Float3, "position"},
        {ShaderDataType::Float2, "texCoords"}
    };
    vertexArrayCube.AddBuffer(vertexBufferCube, layoutCube);
    IndexBuffer indexBufferCube(GeometricTools::UnitCubeIndices.data(), GeometricTools::UnitCubeIndices.size());

    // Initialize the cameras
    currentCamera = &perspectiveCamera; // Set initial camera to perspective

    // Set up perspective camera parameters
    PerspectiveCamera::Frustrum perspectiveFrustrum = {45.0f, 800.0f, 600.0f, 0.1f, 100.0f};
    perspectiveCamera = PerspectiveCamera(perspectiveFrustrum, glm::vec3(0.0f, 3.0f, 10.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));

    // Set up orthographic camera parameters
    OrthographicCamera::Frustrum orthographicFrustrum = {45.0f, 800.0f, 600.0f, 0.1f, 100.0f, -1.0f};
    orthographicCamera = OrthographicCamera(orthographicFrustrum, glm::vec3(0.0f, 0.0f, 10.0f), 0.0f);

    RenderCommands::SetClearColor(1.0f, 1.0f, 1.0f, 1.0f); // Set background color

    //Used for lighting
    float minLight = 0.1f;
    float maxLight = 1.0f;
    float secDuration = 12.0f;
    float timePassed = 0.0f;
    float lastFrameTime = 0.0f;

    // Main render loop
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        processInput(window); // Update rotations and check for camera switch

        //Delta time calculation
        float currentTime = glfwGetTime();
        timePassed += currentTime - lastFrameTime;
        lastFrameTime = currentTime;

        float halfRange = (maxLight - minLight) / 2.0f;
        float midPoint = minLight + halfRange;

        float angle = (timePassed / secDuration) * 2.0f * M_PI;
        float light = midPoint + halfRange * std::sin(angle);

        // Set the clear color and clear the buffers
        RenderCommands::Clear();
        RenderCommands::SetClearColor(light, light, light, 1.0f);

        // Chessboard model matrix
        glm::mat4 chessboardModelMatrix = glm::scale(glm::mat4(1.0f), glm::vec3(5.0f));
        chessboardModelMatrix = glm::rotate(chessboardModelMatrix, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f)); // Rotate to lie on XZ plane

        // Cube model matrix
        glm::mat4 cubeModelMatrix = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 2.0f, 0.0f));
        cubeModelMatrix = glm::rotate(cubeModelMatrix, rotationX, glm::vec3(1.0f, 0.0f, 0.0f)); // Rotate along X-axis
        cubeModelMatrix = glm::rotate(cubeModelMatrix, rotationY, glm::vec3(0.0f, 1.0f, 0.0f)); // Rotate along Y-axis

        // Render chessboard
        shader.Bind();
        shader.setUniformMat4f("u_projection", currentCamera->GetProjectionMatrix());
        shader.setUniformMat4f("u_view", currentCamera->GetViewMatrix());
        shader.setUniformMat4f("u_model", chessboardModelMatrix);
        shader.setUniform1i("chessboardTexture", textureManager->GetUnitByName("chessboardTexture"));
        shader.setUniform1f("u_ambientStrength", light);
        
        vertexArrayGrid.Bind();
        indexBufferGrid.Bind();
        RenderCommands::SetSolidMode(); // Solid mode
        RenderCommands::DrawIndexed(indexBufferGrid.GetCount()); // Draw chessboard

        // Render cube
        cubeShader.Bind();
        cubeShader.setUniformMat4f("u_projection", currentCamera->GetProjectionMatrix());
        cubeShader.setUniformMat4f("u_view", currentCamera->GetViewMatrix());
        cubeShader.setUniformMat4f("u_model", cubeModelMatrix);
        cubeShader.setUniform1i("cubeTexture", textureManager->GetUnitByName("cubeTexture"));
        cubeShader.setUniform1f("u_ambientStrength", light);


        vertexArrayCube.Bind();
        indexBufferCube.Bind();
        RenderCommands::SetSolidMode(); // Solid mode
        RenderCommands::DrawIndexed(indexBufferCube.GetCount()); // Draw cube

        // Optionally render the cube in wireframe mode
        cubeShader.setUniform4f("u_color", 0.0f, 0.0f, 0.0f, 1.0f); // Black for wireframe mode
        RenderCommands::SetWireframeMode(); // Wireframe mode
        RenderCommands::DrawIndexed(indexBufferCube.GetCount()); // Draw cube in wireframe mode

        // Swap buffers
        glfwSwapBuffers(window);
    }

    // Cleanup and exit
    glfwTerminate();
    return EXIT_SUCCESS;
}
