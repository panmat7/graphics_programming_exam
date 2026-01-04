#include "Shader.h"
#include <iostream>
#include <vector>
#include <glm/gtc/type_ptr.hpp>

Shader::Shader(const std::string& vertexSource, const std::string& fragmentSource) {
    GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource);
    GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentSource);
    linkProgram(vertexShader, fragmentShader);
    
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

Shader::~Shader() {
    glDeleteProgram(shaderProgram);
}

void Shader::Bind() const {
    glUseProgram(shaderProgram);
}

void Shader::Unbind() const {
    glUseProgram(0);
}

GLuint Shader::compileShader(GLenum type, const std::string& source) {
    GLuint shader = glCreateShader(type);
    const GLchar* src = source.c_str();
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    GLint isCompiled;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &isCompiled);
    if (isCompiled == GL_FALSE) {
        GLint maxLength = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &maxLength);
        std::vector<GLchar> infoLog(maxLength);
        glGetShaderInfoLog(shader, maxLength, &maxLength, &infoLog[0]);
        glDeleteShader(shader);
        std::cerr << "Shader compilation error: " << infoLog.data() << std::endl;
        throw std::runtime_error("Shader compilation error");
    }

    return shader;
}

void Shader::linkProgram(GLuint vertexShader, GLuint fragmentShader) {
    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    
    GLint isLinked;
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &isLinked);
    if (isLinked == GL_FALSE) {
        GLint maxLength = 0;
        glGetProgramiv(shaderProgram, GL_INFO_LOG_LENGTH, &maxLength);
        std::vector<GLchar> infoLog(maxLength);
        glGetProgramInfoLog(shaderProgram, maxLength, &maxLength, &infoLog[0]);
        glDeleteProgram(shaderProgram);
        std::cerr << "Shader program linking error: " << infoLog.data() << std::endl;
        throw std::runtime_error("Shader program linking error");
    }
}

GLint Shader::getUniformLocation(const std::string& name) {
    return glGetUniformLocation(shaderProgram, name.c_str());
}

void Shader::setUniform1i(const std::string& name, int value) { // Added method
    glUniform1i(getUniformLocation(name), value);
}

void Shader::setUniform1f(const std::string& name, float f) {
    glUniform1f(getUniformLocation(name), f);
}

void Shader::setUniform4f(const std::string& name, float v0, float v1, float v2, float v3) {
    glUniform4f(getUniformLocation(name), v0, v1, v2, v3);
}

void Shader::setUniformMat4f(const std::string& name, const glm::mat4& matrix) { 
    glUniformMatrix4fv(getUniformLocation(name), 1, GL_FALSE, glm::value_ptr(matrix));
}

void Shader::setUniformVec2f(const std::string& name, const glm::vec2& vector) { 
    glUniform2fv(getUniformLocation(name), 1, glm::value_ptr(vector));
}

void Shader::setUniformVec3f(const std::string& name, const glm::vec3& vector) {
    glUniform3fv(getUniformLocation(name), 1, glm::value_ptr(vector));
}
