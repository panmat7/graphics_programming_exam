#ifndef __GORILLA_SHADER_H_
#define __GORILLA_SHADER_H_

#include <string>

const std::string goVertexShader = R"(
#version 430 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 i_normal;

out vec4 vs_normals;
out vec3 vs_fragPosition;

uniform mat4 u_model;
uniform mat4 u_projection;
uniform mat4 u_view;

void main()
{
  gl_Position = u_projection * u_view * u_model * vec4(position, 1.0);
  vs_normals = normalize(u_model * vec4(i_normal, 1.0));
  vs_fragPosition = position;
}
)";

const std::string goFragmentShader = R"(
#version 430 core

in vec4 vs_normals;
in vec3 vs_fragPosition;

uniform samplerCube u_gTexture;
uniform bool u_shouldTexture;
uniform vec3 u_lightPos;
uniform float u_ambS;
uniform float u_diffS;
uniform float u_specS;

out vec4 FragColor;

void main() { //No blending or anything, we just use the texture
  vec3 lightDir = normalize(u_lightPos - vs_fragPosition);
  float diff = max(dot(vs_normals.xyz, lightDir), 0.0) * u_diffS;

  vec3 reflectedLight = normalize(reflect(-lightDir, vs_normals.xyz));
  vec3 observerDirection = normalize(u_lightPos - vs_fragPosition);
  float specFactor = pow(max(dot(observerDirection, reflectedLight), 0.0), 12);
  float spec = specFactor * u_specS;
  
  if(u_shouldTexture) {
    FragColor = texture(u_gTexture, vs_fragPosition);
  } else {
    FragColor = vec4(0.7, 0.2, 0.1, 1.0);
  }

  FragColor = FragColor * (u_ambS + diff + spec);
  FragColor.a = 1.0;
}
)";

#endif // __SKYLINE_SHADER_H_