#ifndef __SUN_SHADER_H_
#define __SUN_SHADER_H_

#include <string>

const std::string sunVertexShader = R"(
#version 430 core

layout(location = 0) in vec3 position;

uniform mat4 u_model;
uniform mat4 u_projection;
uniform mat4 u_view;

void main()
{
  gl_Position = u_projection * u_view * u_model * vec4(position, 1.0);
}
)";

const std::string sunFragmentShader = R"(
#version 430 core

uniform float u_ambS;

out vec4 FragColor;

void main() {
    FragColor = vec4(0.4, 0.4, 0.0, 1.0) + u_ambS;
}
)";

#endif // __SUN_SHADER_H_