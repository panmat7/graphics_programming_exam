#include "VertexArray.h"

VertexArray::VertexArray() {
    glGenVertexArrays(1, &VertexArrayID);
}

VertexArray::~VertexArray() {
    glDeleteVertexArrays(1, &VertexArrayID);
}

void VertexArray::AddBuffer(const VertexBuffer& vb, const BufferLayout& layout) {
    Bind();
    vb.Bind();

    const auto& attributes = layout.GetAttributes();
    GLuint index = 0;

    for (const auto& attribute : attributes) {
        glEnableVertexAttribArray(index);
        glVertexAttribPointer(
            index,
            ShaderDataTypeComponentCount(attribute.Type),
            ShaderDataTypeToOpenGLBaseType(attribute.Type),
            attribute.Normalized,
            layout.GetStride(),
            (const void*)(intptr_t)attribute.Offset
        );
        index++;
    }
}

void VertexArray::SetIndexBuffer(const std::shared_ptr<IndexBuffer>& ib) {
    m_IndexBuffer = ib; // Store the shared_ptr
    Bind();
    ib->Bind(); // Bind the index buffer
}

const std::shared_ptr<IndexBuffer>& VertexArray::GetIndexBuffer() const {
    return m_IndexBuffer;
}

void VertexArray::Bind() const {
    glBindVertexArray(VertexArrayID);
}

void VertexArray::Unbind() const {
    glBindVertexArray(0);
}
