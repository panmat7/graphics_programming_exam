#include <iostream>
#include <glad/glad.h>
#include "GLFWApplication.h"



GLFWApplication::GLFWApplication(const std::string& name, int width, int height)
    : m_name(name), m_width(width), m_height(height), m_window(nullptr) {}

GLFWApplication::~GLFWApplication() {
    glfwDestroyWindow(m_window);
    glfwTerminate();
}

unsigned GLFWApplication::Init() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return EXIT_FAILURE;
    }

    SetupWindow();
    SetupOpenGL();
    
    return EXIT_SUCCESS;
}

void GLFWApplication::SetupWindow() {
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    m_window = glfwCreateWindow(m_width, m_height, m_name.c_str(), nullptr, nullptr);
    if (!m_window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
    }
    glfwMakeContextCurrent(m_window);
}

void GLFWApplication::SetupOpenGL() {
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        exit(EXIT_FAILURE);
    }

    glViewport(0, 0, m_width, m_height);
}

