#ifndef INDEXBUFFER_H
#define INDEXBUFFER_H

#include <glad/glad.h>

class IndexBuffer
{
public:
    IndexBuffer(const GLuint* indices, GLsizei count);
    ~IndexBuffer();

    void Bind() const;
    void Unbind() const;
    void BufferSubData(GLintptr offset, GLsizeiptr size, const void* data) const;

    GLsizei GetCount() const { return IndexCount; }

private:
    GLuint IndexBufferID;
    GLsizei IndexCount;
};

#endif // INDEXBUFFER_H
