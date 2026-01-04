//main.cpp

#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include "GeometricTools.h"
#include "Shader.h"
#include "fragVert.h"

int main(int argc, char **argv) {
    if(!glfwInit()) { //Initializing GLFW
        std::cout << "Failed to initialize GLFW" << std::endl; //If fails, we exit
        return EXIT_FAILURE;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4); //Setting version
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    auto window = glfwCreateWindow(800, 600, "lab2", nullptr, nullptr); //Creating 800x600 window
    glfwMakeContextCurrent(window); //Activating OpenGL context
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress); //Loading OpenGL


    // Create a vertex array for square
    GLuint vertexArraySquare;
    glGenVertexArrays(1, &vertexArraySquare);
    glBindVertexArray(vertexArraySquare);

    //Creating square buffer for square
    GLuint vertexBufferSquare;
    glGenBuffers(1, &vertexBufferSquare);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBufferSquare);

    glBufferData(GL_ARRAY_BUFFER, sizeof(GeometricTools::UnitSquare2D), &GeometricTools::UnitSquare2D, GL_STATIC_DRAW);

    //Vertex buffer for square
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*2, nullptr);
    glEnableVertexAttribArray(0);

    float colorSquare[3*3*2] = {
        0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f,

        0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f,
    };
    //Color buffer for square
    GLuint vertexBufferSquareColor;
    glGenBuffers(1, &vertexBufferSquareColor);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBufferSquareColor);
    glBufferData(GL_ARRAY_BUFFER, sizeof(colorSquare), colorSquare, GL_STATIC_DRAW);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float)*3, nullptr);
    glEnableVertexAttribArray(1);

    // Create a vertex array for triangle
    GLuint vertexArrayTriangle;
    glGenVertexArrays(1, &vertexArrayTriangle);
    glBindVertexArray(vertexArrayTriangle);
    // Create a vertex buffer for triangle
    GLuint vertexBufferTriangle;
    glGenBuffers(1, &vertexBufferTriangle);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBufferTriangle);

    // Populate the vertex buffer for triangle
    glBufferData(GL_ARRAY_BUFFER, sizeof(GeometricTools::UnitTriangle2D), &GeometricTools::UnitTriangle2D, GL_STATIC_DRAW);
    // Binding the attributes for triangle
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*2, nullptr);
    glEnableVertexAttribArray(0);

    float colorTriangle[3*3] = {
        0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f,
    };
    GLuint vertexBufferTrinagleColor;
    glGenBuffers(1, &vertexBufferTrinagleColor);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBufferTrinagleColor);
    glBufferData(GL_ARRAY_BUFFER, sizeof(colorTriangle), colorTriangle, GL_STATIC_DRAW);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float)*3, nullptr);
    glEnableVertexAttribArray(1);

    
    // Generate grid vertices and indices
    auto gridVertices = GeometricTools::UnitGridGeometry2D<5, 5>(); // 5 divisions
    auto gridIndices = GeometricTools::UnitGridTopologyTriangles<5, 5>();

    // Create vertex array for the grid
    GLuint vertexArrayGrid;
    glGenVertexArrays(1, &vertexArrayGrid);
    glBindVertexArray(vertexArrayGrid);

    // Create and bind vertex buffer for grid vertices
    GLuint vertexBufferGrid;
    glGenBuffers(1, &vertexBufferGrid);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBufferGrid);
    glBufferData(GL_ARRAY_BUFFER, gridVertices.size() * sizeof(float), gridVertices.data(), GL_STATIC_DRAW);

    // Set the vertex attribute for position
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 2, nullptr);
    glEnableVertexAttribArray(0);

    // Create and bind element buffer for grid indices
    GLuint elementBufferGrid;
    glGenBuffers(1, &elementBufferGrid);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, elementBufferGrid);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, gridIndices.size() * sizeof(unsigned int), gridIndices.data(), GL_STATIC_DRAW);
    

    glClearColor(0.5f, 0.0f, 0.0f, 1.0f);

    bool alternate = false;
    double currentTime = 0.0;
    double lastTime = 0.0;
    while(!glfwWindowShouldClose(window)) { //Window loop
        glfwPollEvents();

        currentTime = glfwGetTime();
        if (currentTime - lastTime > 1.0)
        {
            alternate = !alternate;
            lastTime = currentTime;
        }

        //Creating color values
        float colorValue1 = (sin(currentTime) / 2.0f) + 0.5f;
        float colorValue2 = (cos(currentTime) / 2.0f) + 0.5f;
        float colorValue3 = (tan(currentTime) / 2.0f) + 0.5f;
        glClearColor(colorValue1, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        //Binding vertex array and buffer
        glBindVertexArray(vertexArraySquare);
        glBindBuffer(GL_ARRAY_BUFFER, vertexBufferSquareColor);
        float colorArray2[] = {
            colorValue1, colorValue2, colorValue3,
            colorValue3, colorValue2, colorValue1,
            colorValue2, colorValue3, colorValue1,

            colorValue1, colorValue2, colorValue3,
            colorValue3, colorValue2, colorValue1,
            colorValue2, colorValue3, colorValue1,
        };
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(colorArray2), colorArray2);


        glDrawArrays(GL_TRIANGLES, 0, 6);

        glBindVertexArray(vertexArrayTriangle);
        glBindBuffer(GL_ARRAY_BUFFER, vertexBufferTrinagleColor);
        float colorArray3[3 * 3] = {
            colorValue1, colorValue1, colorValue2, // Color for vertex 1
            colorValue3, colorValue1, colorValue2, // Color for vertex 2
            colorValue3, colorValue2, colorValue2  // Color for vertex 3
        };
        // Update the color buffer
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(colorArray3), colorArray3);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        
        glBindVertexArray(vertexArrayTriangle);
        glBindBuffer(GL_ARRAY_BUFFER, vertexBufferTrinagleColor);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        // Bind and render the grid
        glBindVertexArray(vertexArrayGrid);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, elementBufferGrid);


        // Bind and render the grid
        glBindVertexArray(vertexArrayGrid);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, elementBufferGrid);
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // Switch to wireframe mode
        glDrawElements(GL_TRIANGLES, gridIndices.size(), GL_UNSIGNED_INT, nullptr);
        //glPolygonMode(GL_FRONT_AND_BACK, GL_FILL); // Switch back to filled mode

        glfwSwapBuffers(window);

    }


    //Terminating
    glfwDestroyWindow(window);
    glfwTerminate();
    return EXIT_SUCCESS;
}
