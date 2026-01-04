#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "lab5.h"
#include "RenderCommands.h"
#include "GeometricTools.h"
#include "shader.h"
#include "iostream"

unsigned Lab5Class::Init() {
    if(GLFWApplication::Init() != 0) return EXIT_FAILURE;

    vao = new VertexArray();
    BufferLayout layout = {
        {ShaderDataType::Float3, "position"},
        {ShaderDataType::Float3, "i_normal"}
    };
    vbo = new VertexBuffer(GeometricTools::UnitCube3D24WNormals.data(), GeometricTools::UnitCube3D24WNormals.size() * sizeof(float));
    ebo = new IndexBuffer(GeometricTools::UnitCube3DTopologyTriangles24.data(), GeometricTools::UnitCube3DTopologyTriangles24.size());
    vao->AddBuffer(*vbo, layout);

    shader = new Shader(vertexShader, fragmentShader);
    
    RenderCommands::SetClearColor(0.3, 0.3, 0.3, 1.0);

    return EXIT_SUCCESS;
}

unsigned Lab5Class::Run() {
    auto cameraPosition = glm::vec3(0.0f, 0.0f, 5.0f);
    
    camera = new PerspectiveCamera({45.0f, 10.0f, 10.0f, 1.0f, -10.0f}, cameraPosition, {0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f});

    
    float radiansX = glm::radians(30.0);
    float radiansY = glm::radians(45.0);

    glm::mat4 rotationX = glm::rotate(glm::mat4(1.0f), radiansX, glm::vec3(1.0f, 0.0f, 0.0f));
    glm::mat4 rotationY = glm::rotate(glm::mat4(1.0f), radiansY, glm::vec3(0.0f, 1.0f, 0.0f));

    glm::mat4 u_model = rotationY * rotationX;

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    while(!glfwWindowShouldClose(m_window)) {
        glfwPollEvents();
        RenderCommands::Clear();

        vao->Bind();
        vbo->Bind();
        ebo->Bind();
        shader->Bind();
        shader->setUniformMat4f("u_projection", camera->GetProjectionMatrix());
        shader->setUniformMat4f("u_view", camera->GetViewMatrix());
        shader->setUniformMat4f("u_model", u_model);
        shader->setUniformVec3f("u_lightPos", cameraPosition);
        shader->setUniform1f("u_diffuseStrength", 0.5);
        shader->setUniform1f("u_specularStrength", 0.5);


        RenderCommands::DrawIndexed(ebo->GetCount());

        glfwSwapBuffers(m_window);
    }

    return 0;
}
