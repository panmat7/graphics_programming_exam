#ifndef __SHADER_H_
#define __SHADER_H_

#include <string>

const std::string vertexShader = R"(
#version 430 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 i_normal;

out vec4 vs_normals;
out vec4 vs_fragPosition;

uniform mat4 u_projection;
uniform mat4 u_view;
uniform mat4 u_model;

void main()
{
  gl_Position = u_projection * u_view * u_model * vec4(position, 1.0);
  vs_normals = normalize(u_model * vec4(i_normal, 1.0));
  vs_fragPosition = u_model * vec4(position, 1.0);
}
)";


const std::string fragmentShader = R"(
#version 430 core

in vec4 vs_normals;
in vec4 vs_fragPosition;

uniform vec3 u_lightPos;
uniform float u_diffuseStrength;
uniform float u_specularStrength;

out vec4 FragColor;

void main() {
    vec3 lightDir = normalize(u_lightPos - vs_fragPosition.xyz);
    float diff = max(dot(vs_normals.xyz, lightDir), 0.0) * u_diffuseStrength;
    
    vec3 reflectedLight = normalize(reflect(-lightDir, vs_normals.xyz));
    vec3 observerDirection = normalize(u_lightPos - vs_fragPosition.xyz);
    float specFactor = pow(max(dot(observerDirection, reflectedLight), 0.0), 12);
    float specular = specFactor * u_specularStrength;
    vec4 result = vec4(0.1, 0.1, 0.7, 1.0) * (0.5 + diff + specular);
    
    FragColor = result;
}
)";

#endif //__SHADER_H_