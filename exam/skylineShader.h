#ifndef __SKYLINE_SHADER_H_
#define __SKYLINE_SHADER_H_

#include <string>

const std::string slVertexShader = R"(
#version 430 core

layout(location = 0) in vec3 position;
layout(location = 1) in float color;
layout(location = 2) in vec2 texCoords;
layout(location = 3) in vec3 normals;

uniform mat4 u_projection;
uniform mat4 u_view;

out float vs_color;
out vec2 vs_tPos;
out vec3 vs_normals;
out vec3 vs_fragPosition;

void main()
{
  gl_Position = u_projection * u_view * vec4(position, 1.0);
  vs_fragPosition = position;
  vs_color = color;
  vs_tPos = texCoords;
  vs_normals = normals;
}
)";

const std::string slFragmentShader = R"(
#version 430 core

in float vs_color;
in vec2 vs_tPos;
in vec3 vs_normals;
in vec3 vs_fragPosition;

uniform sampler2D u_bTexture;
uniform bool u_shouldTexture;
uniform vec3 u_lightPos;
uniform float u_ambS;
uniform float u_diffS;
uniform float u_specS;

out vec4 color;

void main()
{
    vec3 lightDir = normalize(u_lightPos - vs_fragPosition);
    float diff = max(dot(vs_normals.xyz, lightDir), 0.0) * u_diffS;

    vec3 reflectedLight = normalize(reflect(-lightDir, vs_normals.xyz));
    vec3 observerDirection = normalize(u_lightPos - vs_fragPosition);
    float specFactor = pow(max(dot(observerDirection, reflectedLight), 0.0), 12);
    float spec = specFactor * u_specS;
    
    color = vec4(vs_color, vs_color, vs_color, 1.0);
    if(u_shouldTexture) {
      color = mix(color, texture(u_bTexture, vs_tPos), 0.3);
    }

    color = color * (u_ambS + diff + spec);
    color.a = 1.0;
}
)";

#endif //__SKYLINE_SHADER_H_