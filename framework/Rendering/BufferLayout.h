#ifndef BUFFERLAYOUT_H
#define BUFFERLAYOUT_H

#include <vector>
#include <string>
#include "Shader.h"

struct BufferAttribute {
    // Constructor
    BufferAttribute(ShaderDataType type, const std::string &name, GLboolean normalized = false)
        : Name(name), Type(type), Size(ShaderDataTypeSize(type)), Offset(0), Normalized(normalized) {}

    std::string Name;
    ShaderDataType Type;
    GLuint Size;
    GLuint Offset;
    GLboolean Normalized;
};

class BufferLayout {
public:
    BufferLayout() {}
    BufferLayout(const std::initializer_list<BufferAttribute> &attributes)
        : Attributes(attributes) {
        CalculateOffsetAndStride();
    }

    inline const std::vector<BufferAttribute>& GetAttributes() const { return Attributes; }
    inline GLsizei GetStride() const { return Stride; }

    auto begin() { return Attributes.begin(); }
    auto end() { return Attributes.end(); }
    auto begin() const { return Attributes.begin(); }
    auto end() const { return Attributes.end(); }

private:
    void CalculateOffsetAndStride() {
        GLsizei offset = 0;
        Stride = 0;
        for (auto &attribute : Attributes) {
            attribute.Offset = offset;
            offset += attribute.Size;
            Stride += attribute.Size;
        }
    }

private:
    std::vector<BufferAttribute> Attributes;
    GLsizei Stride = 0;  // Initialize Stride
};

#endif // BUFFERLAYOUT_H
