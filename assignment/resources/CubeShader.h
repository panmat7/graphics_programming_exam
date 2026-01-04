#ifndef __CUBESHADER_H_
#define __CUBESHADER_H_

#include <string>

const std::string cubeVertexShaderSrc = R"(
#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec2 aTexCoord;

out vec3 f_textureCoords;
out vec3 f_fragPos;
uniform mat4 u_projection;
uniform mat4 u_view;
uniform mat4 u_model;

void main() {
    gl_Position = u_projection * u_view * u_model * vec4(aPos, 1.0);
    f_textureCoords = aPos;
}  
)";

const std::string cubeFragmentShaderSrc = R"(
#version 330 core
out vec4 FragColor;

uniform vec3 u_color;
uniform samplerCube u_pieceTexture;
uniform bool u_blend;

in vec3 f_textureCoords;

void main() {
    FragColor = vec4(u_color, 1.0);
    if(u_blend) {
        FragColor = mix(FragColor, texture(u_pieceTexture, f_textureCoords), 0.6);
    }
}

)";


#endif // __CUBESHADER_H_