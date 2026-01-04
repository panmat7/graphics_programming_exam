// RenderCommands.h
#ifndef RENDERCOMMANDS_H
#define RENDERCOMMANDS_H

#include <glad/glad.h>

namespace RenderCommands {
    void Clear() {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void SetClearColor(float r, float g, float b, float a) {
        glClearColor(r, g, b, a);
    }

    void SetPolygonMode(GLenum mode) {
        glPolygonMode(GL_FRONT_AND_BACK, mode);
    }

    void DrawIndexed(const GLuint indexCount) {
        glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, nullptr);
    }

    void SetWireframeMode() {
        SetPolygonMode(GL_LINE);
    }

    void SetSolidMode() {
        SetPolygonMode(GL_FILL);
    }
}

#endif // RENDERCOMMANDS_H
