#ifndef __EXAM_H_
#define __EXAM_H_

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "GLFWApplication.h"
#include "VertexArray.h"
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "Shader.h"
#include "TextureManager.h"
#include "PerspectiveCamera.h"

class ExamProject : public GLFWApplication {
    public:
    ExamProject(const std::string& name, int width, int height) : GLFWApplication(name, width, height) {}
    ~ExamProject();

    virtual unsigned Init() override;
    virtual unsigned Run() override;
    void ResetVariables(); //Ensures that everthing is reset upon new init

    private:
    //Initialization function
    void initializeSkyline();
    void initializeGorillas();
    void initializeSun();
    void initializeLines();
    void initializeCoconut();
    void initializeTextures();

    

    //General functions
    int processInput(float delta);
    void checkCollision(glm::mat4 l, glm::mat4 r);
    void changeTurn();
    void loss(bool left);
    void updateDayTime(float timePassed);
    glm::vec3 getCameraLookAt();
    glm::vec3 calculatePosition();

    //Helper functions
    int randomIntInRange(int x, int y) {
        return x + (rand() % (y - x + 1));
    }
    void rotateAroundPoint(glm::mat4 &model, glm::vec3 point);

    //Variables
    struct { //Game logic variables struct
        bool leftTurn = true;
        bool pause = false;
        bool throwCoconut = false;
        float throwDegree = 0.0;
        float throwStrength = 0.0;
    } logic;

    //Drawing objects
    VertexArray* skylineVAO;
    VertexBuffer* skylineVBO;
    IndexBuffer* skylineEBO;
    Shader* skylineShader;
    std::vector<glm::vec2> skylineCollisionBoxes;

    VertexArray* gorillaVAO;
    VertexBuffer* gorillaVBO;
    IndexBuffer* gorillaEBO;
    Shader* gorillaShader;
    std::pair<glm::vec3, glm::vec3> gorillaPositions;
    bool deadLeft = false;
    bool deadRight = false;

    VertexArray* sunVAO;
    VertexBuffer* sunVBO;
    IndexBuffer* sunEBO;
    Shader* sunShader;
    //Lighting
    glm::vec3 sunPos;
    bool moveSun = true;
    float dayTime = 0;
    float ambientStrength  = 0.5;
    float diffuseStrength  = 0.5;
    float specularStrength = 0.5;


    VertexArray* angleIndicatorVAO;
    VertexBuffer* angleIndicatorVBO;
    VertexArray* strengthIndicatorVAO;
    VertexBuffer* strengthIndicatorVBO;
    Shader* lineShader;

    VertexArray* coconutVAO;
    VertexBuffer* coconutVBO;
    IndexBuffer* coconutEBO;
    Shader* coconutShader;
    glm::mat4 coconutMatrix = glm::mat4(1.0f);
    glm::vec3 startingPos;
    float coconutScale = 0.05;
    float passedTime = 0.0;
    bool exitingBody = true;

    TextureManager* tManager;
    bool textures = true;

    //Camera variables
    PerspectiveCamera* camera;
    glm::vec3 camOriginalPos;
    glm::vec3 camDistanceMoved;
    float camRotationX = 0.0;
    float camRotationY = 0.0;

    //Keyboard variables
    bool spacebarPressed = false;
    bool texturesPressed = false;
    bool sunPressed = false;
};

#endif // __EXAM_H_