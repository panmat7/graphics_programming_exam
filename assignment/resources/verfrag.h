#ifndef __VERFRAG_H_
#define __VERFRAG_H_

const std::string vertexShaderSrc = R"(
#version 430 core

layout(location = 0) in vec2 position;

out vec2 coords;
uniform mat4 u_projection;
uniform mat4 u_view;
uniform mat4 u_model;


void main()
{
  gl_Position = u_projection * u_view * u_model * vec4(position, 0, 1);
  coords = position;
}
)";

const std::string fragmentShaderSrc = R"(
#version 430 core

in vec2 coords;

uniform vec2 u_cursorCoords;
uniform sampler2D u_boardTexture;
uniform bool u_blend;

out vec4 TileColor;

void main()
{
  int row = int(floor((coords.y + 1.0) / 2.0 * 8));
  int col = int(floor((coords.x + 1.0) / 2.0 * 8));

  // Calculate if the current square is black or white
  if ((row + col) % 2 == 0) {
      TileColor = vec4(1.0, 1.0, 1.0, 1.0); // White color
      if(u_cursorCoords.y == row && u_cursorCoords.x == col) { //Adding tint if cursor
         TileColor = TileColor - vec4(0.35, 0.0, 0.35, 1.0);
      }
  } else {
      TileColor = vec4(0.0, 0.0, 0.0, 1.0); // Black color
      if(u_cursorCoords.y == row && u_cursorCoords.x == col) {
         TileColor = TileColor + vec4(0.0, 0.35, 0.0, 1.0);
      }
  }

  if(u_blend) {
    TileColor = mix(TileColor, texture(u_boardTexture, coords), 0.7);
  }
}
)";


#endif // verfrag