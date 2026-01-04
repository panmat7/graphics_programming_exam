#ifndef __LAB5_H_
#define __LAB5_H_

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "GLFWApplication.h"
#include "VertexArray.h"
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "PerspectiveCamera.h"

class Lab5Class : public GLFWApplication {
    public:
    Lab5Class(const std::string& name, int width, int height) : GLFWApplication(name, width, height) {}
    ~Lab5Class() {
        delete vbo;
        delete ebo;
        delete shader;
        delete vao;
        delete camera;
    }

    virtual unsigned Init() override;
    virtual unsigned Run() override;

    private:
    VertexArray* vao;
    VertexBuffer* vbo;
    IndexBuffer* ebo;
    Shader* shader;
    PerspectiveCamera* camera;
};

#endif //__LAB5_H_