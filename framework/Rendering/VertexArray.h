#ifndef VERTEXARRAY_H
#define VERTEXARRAY_H

#include <glad/glad.h>
#include <memory>
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "BufferLayout.h"

class VertexArray
{
public:
    VertexArray();
    ~VertexArray();

    void AddBuffer(const VertexBuffer& vb, const BufferLayout& layout);
    void SetIndexBuffer(const std::shared_ptr<IndexBuffer>& ib);
    const std::shared_ptr<IndexBuffer>& GetIndexBuffer() const;

    void Bind() const;
    void Unbind() const;

private:
    GLuint VertexArrayID;
    std::shared_ptr<IndexBuffer> m_IndexBuffer;
};

#endif // VERTEXARRAY_H
