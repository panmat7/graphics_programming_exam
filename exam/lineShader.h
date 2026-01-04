#ifndef __ANGLE_INDICATOR_SHADER_H_
#define __ANGLE_INDICATOR_SHADER_H_

#include <string>

const std::string lVertexShader = R"(
#version 430 core

layout(location = 0) in vec2 position;
layout(location = 1) in vec3 color;

uniform mat4 u_model;
uniform mat4 u_projection;
uniform mat4 u_view;
uniform bool u_sl = false;

out vec3 v_color;

void main()
{
  if(!u_sl) {
    gl_Position = u_projection * u_view * u_model * vec4(position, -0.1, 1.0);
  } else {
    gl_Position = u_model * vec4(position, -0.1, 1.0);
  }
  v_color = color;
}
)";

const std::string lFragmentShader = R"(
#version 430 core

out vec4 FragColor;

in vec3 v_color;

void main() {
    FragColor = vec4(v_color, 1.0);
}
)";

#endif // __ANGLE_INDICATOR_SHADER_H_