#include <string>

// Vertex shader source code for the chessboard
    const std::string vertexShaderSrc = R"(
    #version 430 core

    layout(location = 0) in vec2 position;
    layout(location = 1) in vec2 texCoords;

    out vec2 fragTexCoords;

    uniform mat4 u_projection;
    uniform mat4 u_view;
    uniform mat4 u_model;

    void main() {
        gl_Position = u_projection * u_view * u_model * vec4(position, 0, 1);
        fragTexCoords = texCoords; // Pass texture coordinates to fragment shader
    }
    )";

    // Fragment shader source code for the chessboard
    const std::string fragmentShaderSrc = R"(
    #version 430 core

    in vec2 fragTexCoords;
    out vec4 TileColor;

    uniform sampler2D chessboardTexture; // Texture sampler
    uniform float u_ambientStrength;

    void main() {
        TileColor = texture(chessboardTexture, fragTexCoords); // Use the texture
        TileColor = u_ambientStrength * TileColor;
    }
    )";

    // Vertex shader source code for the cube
    const std::string cubeVertexShaderSrc = R"(
    // Vertex shader for cube
    #version 430 core

    layout(location = 0) in vec3 position;

    out vec3 fragTexCoords; // Change this to vec3

    uniform mat4 u_projection;
    uniform mat4 u_view;
    uniform mat4 u_model;

    void main() {
        gl_Position = u_projection * u_view * u_model * vec4(position, 1.0);
        fragTexCoords = position; // Use position as texture coordinates for cube mapping
    }


    )";

    // Fragment shader source code for the cube
    const std::string cubeFragmentShaderSrc = R"(
    // Fragment shader for cube
    #version 430 core

    in vec3 fragTexCoords; // Change this to vec3
    out vec4 FragColor;
    uniform float u_ambientStrength;

    uniform samplerCube cubeTexture; // Use samplerCube for cube mapping

    void main() {
        FragColor = texture(cubeTexture, fragTexCoords); // Use the cube map texture
        FragColor = u_ambientStrength * FragColor;
    }


    )";