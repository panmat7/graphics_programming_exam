#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include "GeometricTools.h"
#include "Shader.h"
#include "fragVert.h"
#include "VertexBuffer.h"
#include "IndexBuffer.h" // Include the IndexBuffer header
#include "VertexArray.h"
#include "BufferLayout.h"

int main(int argc, char **argv) {
    if (!glfwInit()) {
        std::cout << "Failed to initialize GLFW" << std::endl;
        return EXIT_FAILURE;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    auto window = glfwCreateWindow(800, 600, "lab2", nullptr, nullptr);
    glfwMakeContextCurrent(window);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

    // Create vertex array for square
    VertexArray vertexArraySquare;

    // Define layout for square: positions and colors
    BufferLayout layoutSquare = {
        {ShaderDataType::Float2, "position"}, // 2D position
        {ShaderDataType::Float3, "color"}      // 3D color
    };

    // Create vertex buffer for square positions
    VertexBuffer vertexBufferSquare(GeometricTools::UnitSquare2D.data(), GeometricTools::UnitSquare2D.size() * sizeof(float));
    vertexArraySquare.AddBuffer(vertexBufferSquare, layoutSquare);

    // Create vertex buffer for square colors
    float colorSquare[3 * 3 * 2] = {
        0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f,
    };
    VertexBuffer vertexBufferSquareColor(colorSquare, sizeof(colorSquare));
    vertexArraySquare.AddBuffer(vertexBufferSquareColor, layoutSquare); // Add color buffer

    // Create vertex array for triangle
    VertexArray vertexArrayTriangle;

    // Define layout for triangle: positions and colors
    BufferLayout layoutTriangle = {
        {ShaderDataType::Float2, "position"},
        {ShaderDataType::Float3, "color"}
    };

    // Create vertex buffer for triangle positions
    VertexBuffer vertexBufferTriangle(GeometricTools::UnitTriangle2D.data(), GeometricTools::UnitTriangle2D.size() * sizeof(float));
    vertexArrayTriangle.AddBuffer(vertexBufferTriangle, layoutTriangle);

    // Create vertex buffer for triangle colors
    float colorTriangle[3 * 3] = {
        0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f,
    };
    VertexBuffer vertexBufferTriangleColor(colorTriangle, sizeof(colorTriangle));
    vertexArrayTriangle.AddBuffer(vertexBufferTriangleColor, layoutTriangle); // Add color buffer

    // Generate grid vertices and indices
    auto gridVertices = GeometricTools::UnitGridGeometry2D<5, 5>(); // 5 divisions
    auto gridIndices = GeometricTools::UnitGridTopologyTriangles<5, 5>();

    // Create vertex array for the grid
    VertexArray vertexArrayGrid;

    // Define layout for grid: positions only
    BufferLayout layoutGrid = {
        {ShaderDataType::Float2, "position"}
    };

    // Create vertex buffer for grid vertices
    VertexBuffer vertexBufferGrid(gridVertices.data(), gridVertices.size() * sizeof(float));
    vertexArrayGrid.AddBuffer(vertexBufferGrid, layoutGrid);

    // Create IndexBuffer instance for the grid
    IndexBuffer indexBufferGrid(gridIndices.data(), gridIndices.size());

    glClearColor(0.5f, 0.0f, 0.0f, 1.0f);

    bool alternate = false;
    double currentTime = 0.0;
    double lastTime = 0.0;
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        currentTime = glfwGetTime();
        if (currentTime - lastTime > 1.0) {
            alternate = !alternate;
            lastTime = currentTime;
        }

        float colorValue1 = (sin(currentTime) / 2.0f) + 0.5f;
        float colorValue2 = (cos(currentTime) / 2.0f) + 0.5f;
        float colorValue3 = (tan(currentTime) / 2.0f) + 0.5f;
        glClearColor(1.0, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Render square
        vertexArraySquare.Bind();
        float colorArray2[] = {
            colorValue1, colorValue2, colorValue3,
            colorValue3, colorValue2, colorValue1,
            colorValue2, colorValue3, colorValue1,
            colorValue1, colorValue2, colorValue3,
            colorValue3, colorValue2, colorValue1,
            colorValue2, colorValue3, colorValue1,
        };
        vertexBufferSquareColor.BufferSubData(0, sizeof(colorArray2), colorArray2);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        // Render triangle
        vertexArrayTriangle.Bind();
        float colorArray3[3 * 3] = {
            colorValue1, colorValue1, colorValue2,
            colorValue3, colorValue1, colorValue2,
            colorValue3, colorValue2, colorValue2
        };
        vertexBufferTriangleColor.BufferSubData(0, sizeof(colorArray3), colorArray3);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        // Bind and render the grid
        vertexArrayGrid.Bind();
        indexBufferGrid.Bind(); // Bind the index buffer
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // Switch to wireframe mode
        glDrawElements(GL_TRIANGLES, indexBufferGrid.GetCount(), GL_UNSIGNED_INT, nullptr); // Use the index count

        glfwSwapBuffers(window);
    }

    // Terminating
    glfwDestroyWindow(window);
    glfwTerminate();
    return EXIT_SUCCESS;
}
