#ifndef GLFWAPPLICATION_H
#define GLFWAPPLICATION_H

#include <string>
#include <GLFW/glfw3.h>

class GLFWApplication {
public:
    GLFWApplication(const std::string& name, int width, int height);
    virtual ~GLFWApplication();
    
    virtual unsigned Init();
    virtual unsigned Run() = 0; // Start the rendering loop
    
    protected:
    void SetupWindow();
    void SetupOpenGL();

    std::string m_name;
    int m_width, m_height;
    GLFWwindow* m_window;
};

#endif
