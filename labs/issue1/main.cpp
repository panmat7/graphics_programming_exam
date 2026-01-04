//SECTION 1
#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include "GeometricTools.h"

int main(int argc, char **argv) {
    if(!glfwInit()) { //Initializing GLFW
        std::cout << "Failed to initialize GLFW" << std::endl; //If fails, we exit
        return EXIT_FAILURE;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4); //Setting version
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    auto window = glfwCreateWindow(800, 600, "lab1", nullptr, nullptr); //Creating 800x600 window
    glfwMakeContextCurrent(window); //Activating OpenGL context
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress); //Loading OpenGL

    float triangle[3*3*2] = {
        -0.7f, -0.7f, 0.0f, 0.0f, 0.0f,
         0.7f, -0.7f, 0.0f, 0.0f, 0.0f,
         0.0f,  0.7f, 0.0f, 0.0f, 0.0f
      };

    float square[6*3*2] = {
        -0.5f, -0.5f, 0.0f, 0.0f, 0.0f,
         0.5f, -0.5f, 0.0f, 0.0f, 0.0f,
        -0.5f,  0.5f, 0.0f, 0.0f, 0.0f,

         0.5f, -0.5f, 0.0f, 0.0f, 0.0f,
         0.5f,  0.5f, 0.0f, 0.0f, 0.0f,
        -0.5f,  0.5f, 0.0f, 0.0f, 0.0f
    };

    // Create a vertex array
    GLuint vertexArraySquare;
    glGenVertexArrays(1, &vertexArraySquare);
    glBindVertexArray(vertexArraySquare);

    //Creating square buffer
    GLuint vertexBufferSquare;
    glGenBuffers(1, &vertexBufferSquare);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBufferSquare);

    glBufferData(GL_ARRAY_BUFFER, sizeof(GeometricTools::UnitSquare2D), &GeometricTools::UnitSquare2D, GL_STATIC_DRAW);

    //Vertex buffer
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
    //Color buffer
    GLuint vertexBufferSquareColor;
    glGenBuffers(1, &vertexBufferSquareColor);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBufferSquareColor);
    glBufferData(GL_ARRAY_BUFFER, sizeof(colorSquare), colorSquare, GL_STATIC_DRAW);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float)*3, nullptr);
    glEnableVertexAttribArray(1);

    GLuint vertexArrayTriangle;
    glGenVertexArrays(1, &vertexArrayTriangle);
    glBindVertexArray(vertexArrayTriangle);
    // Create a vertex buffer
    GLuint vertexBufferTriangle;
    glGenBuffers(1, &vertexBufferTriangle);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBufferTriangle);

    // Populate the vertex buffer
    glBufferData(GL_ARRAY_BUFFER, sizeof(GeometricTools::UnitTriangle2D), &GeometricTools::UnitTriangle2D, GL_STATIC_DRAW);
    // Binding the attributes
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

    const std::string vertexShaderSrc = R"(
#version 430 core

layout(location = 0) in vec2 position;
layout(location = 1) in vec3 a_Color;

out vec4 v_Color;

void main()
{
  gl_Position = vec4(position, 1, 1);
  v_Color = vec4(a_Color, 1);
}
)";

    const std::string fragmentShaderSrc = R"(
#version 430 core

in vec4 v_Color;

out vec4 color;
void main()
{
  color = v_Color;
}
)";

    // Compile the vertex shader
    auto vertexShader = glCreateShader(GL_VERTEX_SHADER);
    const GLchar* vss = vertexShaderSrc.c_str();
    glShaderSource(vertexShader, 1, &vss, nullptr);
    glCompileShader(vertexShader);

    // Compile the fragment shader
    auto fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    const GLchar* fss = fragmentShaderSrc.c_str();
    glShaderSource(fragmentShader, 1, &fss, nullptr);
    glCompileShader(fragmentShader);

    // Create a shader program
    auto shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);

    glLinkProgram(shaderProgram);
    glValidateProgram(shaderProgram);

    // Shader objects can be deleted once they
    // have been linked in a shader program
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    glUseProgram(shaderProgram);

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
        glClearColor(1.f, 1.f, 1.f, 1.0f);

        std::cout << "Hello OpenGL!" << std::endl;
        glClear(GL_COLOR_BUFFER_BIT);

        //Binding vertex array and buffer
        glBindVertexArray(vertexArraySquare);
        glBindBuffer(GL_ARRAY_BUFFER, vertexBufferSquareColor);
        float colorArray2[] = {
            0.f, 0.f, colorValue2,
            0.f, 0.f, colorValue2,
            0.f, 0.f, colorValue2,

            0.f, 0.f, colorValue2,
            0.f, 0.f, colorValue2,
            0.f, 0.f, colorValue2,
        };
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(colorArray2), colorArray2);


        glDrawArrays(GL_TRIANGLES, 0, 6);

        glBindVertexArray(vertexArrayTriangle);
        glBindBuffer(GL_ARRAY_BUFFER, vertexBufferTrinagleColor);
        float colorArray3[3 * 3] = {
            0.f, colorValue3, 0.f, // Color for vertex 1
            0.f, colorValue3, 0.f, // Color for vertex 2
            0.f, colorValue3, 0.f  // Color for vertex 3
        };
        // Update the color buffer
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(colorArray3), colorArray3);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glfwSwapBuffers(window);
    }

    //Terminating
    glfwDestroyWindow(window);
    glfwTerminate();
    return EXIT_SUCCESS;
}
