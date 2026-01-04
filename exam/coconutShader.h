#ifndef __COCONUT_SHADER_H_
#define __COCONUT_SHADER_H_

#include <string>

const std::string cnVertexShader = R"(
#version 430 core

layout(location = 0) in vec3 position;

uniform mat4 u_model;
uniform mat4 u_projection;
uniform mat4 u_view;
uniform vec3 u_movement;

out vec3 vs_normal;
out vec3 vs_fragPosition;

void main()
{
  gl_Position = u_projection * u_view * u_model * vec4((position + u_movement), 1.0);
  vs_normal = normalize(position.xyz);
  vs_fragPosition = (u_model * vec4((position + u_movement), 1.0)).xyz;
}
)";

const std::string cnFragmentShader = R"(
#version 430 core

in vec3 vs_normals;
in vec3 vs_fragPosition;

uniform vec3 u_lightPos;
uniform float u_ambS;
uniform float u_diffS;
uniform float u_specS;

out vec4 FragColor;

void main() {
  vec3 lightDir = normalize(u_lightPos - vs_fragPosition);
  float diff = max(dot(vs_normals.xyz, lightDir), 0.0) * u_diffS;

  vec3 reflectedLight = normalize(reflect(-lightDir, vs_normals.xyz));
  vec3 observerDirection = normalize(u_lightPos - vs_fragPosition);
  float specFactor = pow(max(dot(observerDirection, reflectedLight), 0.0), 12);
  float spec = specFactor * u_specS;
  

  FragColor = vec4(0.7, 0.4, 0.1, 1.0) * (u_ambS + diff + spec);
  FragColor.a = 1.0;
}
)";

#endif // __COCONUT_SHADER_H_