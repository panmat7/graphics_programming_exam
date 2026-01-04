#ifndef __FRAGVERT_H_
#define __FRAGVERT_H_

#include <string>
  
    const std::string vertexShaderSrc = R"(
#version 430 core

layout(location = 0) in vec2 position;
layout(location = 1) in vec3 a_Color;

out vec4 v_Color;

void main()
{
  gl_Position = vec4(position, 1, 1);
  v_Color = vec4(a_Color, 1);
}
)";

    const std::string fragmentShaderSrc = R"(
#version 430 core

in vec4 v_Color;

out vec4 color;
void main()
{
  color = v_Color;
}
)";


#endif // __FRAGVERT_H_