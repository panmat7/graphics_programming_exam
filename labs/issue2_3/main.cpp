#include <iostream>
#include "glad/glad.h"
#include "GLFW/glfw3.h"
#include "GeometricTools.h"
#include <set>
#include <cmath>



const std::string vertexShaderSrc = R"(
#version 430 core

layout(location = 0) in vec4 position;
layout(location = 1) in vec4 a_color;

out vec4 v_Color;

void main()
{
  gl_Position = position;
  v_Color = a_color;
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





void error_callback( int error, const char* description){
    fprintf(stderr, "Error: %s\n", description);
}

  

int main(int argc, char** argv)
{
    // GLFW initialization code (SECTION 2)


    

    if (!glfwInit()) {
        std::cout << "Failed to initialize GLFW" << std::endl;
        glfwSetErrorCallback(error_callback);
        return -1;
    }

    // OpenGL initialization code (SECTION 3)

   
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);


       // OpenGL data transfer code (SECTION 4)

    GLFWwindow* window = glfwCreateWindow(1920, 1080, "New Window", NULL, NULL);

    glfwMakeContextCurrent(window);

    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);



float square[] = { // 6 vertices x 3 coordinate components
        // First Triangle
        -0.25f, -0.25f, 0.60f, 1.0f, 0.70f,
         0.25f, -0.25f, 0.90f, 0.5f, 0.10f,
        -0.25f,  0.25f, 1.0f, 0.90f, 0.10f,

        // Second Triangle
        0.25f, -0.25f, 0.60f, 1.0f, 0.70f,
         0.25f, 0.25f, 0.90f, 0.5f, 0.10f,
        -0.25f,  0.25f, 1.0f, 0.90f, 0.10f,
};

    float triangle[] = { // 3 vertices x 3 coordinate components
         -0.30f, -0.30f, 1.0f, 0.10f, 0.10f,
         0.30f, -0.30f, 1.0f, 0.30f, 0.90f,
         0.0f,  0.30f, 0.0f, 0.90f, 0.10f,
};

    
if(!window){
        std::cout << "Failed to create a window";
    }
  


// Create a vertex array
    GLuint SvertexArrayId;
    glGenVertexArrays(1, &SvertexArrayId);
    glBindVertexArray(SvertexArrayId);


// Create a vertex buffer for Square
    GLuint SvertexBufferId;
    glGenBuffers(1, &SvertexBufferId);
    glBindBuffer(GL_ARRAY_BUFFER, SvertexBufferId);
    
// Populate the vertex buffer for square

    glBufferData(GL_ARRAY_BUFFER, sizeof(square), square, GL_STATIC_DRAW);

// Set the layout of the bound buffer
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*5, nullptr);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float)*5, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    
    // Create a vertex array
    GLuint TvertexArrayId;
    glGenVertexArrays(1, &TvertexArrayId);
    glBindVertexArray(TvertexArrayId);


// Create a vertex buffer for Triangle
    GLuint TvertexBufferId;
    glGenBuffers(1, &TvertexBufferId);
    glBindBuffer(GL_ARRAY_BUFFER, TvertexBufferId);
    

// Populate the vertex buffer for square
    glBufferData(GL_ARRAY_BUFFER, sizeof(triangle), triangle, GL_STATIC_DRAW);
    // Set the layout of the bound buffer
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*5, nullptr);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float)*5, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);




    // Compile the vertex shader for Square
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


// Shader objects can be deleted once they 
// have been linked in a shader program
glDeleteShader(vertexShader);
glDeleteShader(fragmentShader);
glDeleteShader(vertexShader);
glDeleteShader(fragmentShader);



glClearColor(0.5f, 0.0f, 0.0f, 1.0f);



    // Application loop code (SECTION 5)


 bool alternate = false;
  double currentTime = 0.0;
  double lastTime = 0.0;
  glfwSetTime(0.0);
    while (!glfwWindowShouldClose(window))
    {
    glfwPollEvents();

    // Time management for alternate flag
    currentTime = glfwGetTime();
    if (currentTime - lastTime > 1.0)
      {
      alternate = !alternate;
      lastTime = currentTime;
      }

    glClear(GL_COLOR_BUFFER_BIT);

        float colorValue1 = (sin(currentTime) / 2.0f) + 0.5f;
        float colorValue2 = (cos(currentTime) / 2.0f) + 0.5f;
        float colorValue3 = (tan(currentTime) / 2.0f) + 0.5f;

    glClear(GL_COLOR_BUFFER_BIT);
    //Draw Square

    glBindVertexArray(SvertexArrayId);
    glUseProgram(shaderProgram);
    glBindBuffer(GL_ARRAY_BUFFER, SvertexBufferId);


    float colorArray2[] = {colorValue2, colorValue2, colorValue2};

    for(int i = 2; i < std::size(square); i+=5){
    glBufferSubData(GL_ARRAY_BUFFER, sizeof(float)* i, sizeof(float)* 3, &colorArray2);
    }
    glDrawArrays(GL_TRIANGLES, 0, 6);

    //Draw Triangle
    glBindVertexArray(TvertexArrayId);
    glUseProgram(shaderProgram);
    glBindBuffer(GL_ARRAY_BUFFER, TvertexBufferId);
    float colorArray3[] = {colorValue3, colorValue3, colorValue3};

    for(int i = 2; i < std::size(triangle); i+=5){
    glBufferSubData(GL_ARRAY_BUFFER, sizeof(float)* i, sizeof(float)* 3, &colorArray3);
    }
    glDrawArrays(GL_TRIANGLES, 0, 3);


    glfwSwapBuffers(window);


    }


    // Termination code (SECTION 6)
    
    glDeleteVertexArrays(1, &SvertexArrayId);
    glDeleteBuffers(1, &SvertexArrayId);
    glDeleteVertexArrays(1, &TvertexArrayId);
    glDeleteBuffers(1, &TvertexArrayId);
    glDeleteProgram(shaderProgram);

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
