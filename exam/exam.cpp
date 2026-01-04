#include "exam.h"
#include "GeometricTools.h"
#include "RenderCommands.h"

//Shaders
#include "skylineShader.h"
#include "gorillaShader.h"
#include "sunShader.h"
#include "lineShader.h"
#include "coconutShader.h"

#include <iostream>

ExamProject::~ExamProject() {
    delete skylineVBO;
    delete skylineEBO;
    delete skylineVAO;
    delete skylineShader;

    delete gorillaVBO;
    delete gorillaEBO;
    delete gorillaVAO;
    delete gorillaShader;

    delete sunVBO;
    delete sunEBO;
    delete sunVAO;
    delete sunShader;

    delete coconutVBO;
    delete coconutEBO;
    delete coconutVAO;
    delete coconutShader;

    delete angleIndicatorVBO;
    delete angleIndicatorVAO;
    delete strengthIndicatorVBO;
    delete strengthIndicatorVAO;
    delete lineShader;

    delete camera;
}

//Sets and clears some non-pointer variables again
void ExamProject::ResetVariables() {
    struct {
        bool leftTurn = true;
        bool pause = false;
        bool throwCoconut = false;
        float throwDegree = 0.0;
        float throwStrength = 0.0;
    } logic;
    skylineCollisionBoxes.clear();
    dayTime = 0;
    ambientStrength  = 0.5;
    diffuseStrength  = 0.5;
    specularStrength = 0.5;
    camDistanceMoved = glm::vec3(0.0);
}

unsigned int ExamProject::Init() {
    if(GLFWApplication::Init() != 0) return EXIT_FAILURE;
    
    srand(time(NULL)); //Using time to create a seed

    initializeSkyline();
    initializeGorillas();
    initializeSun();    
    initializeLines();
    initializeCoconut();
    initializeTextures();

    RenderCommands::SetClearColor(0.1, 0.3, 0.7, 1.0);

    return EXIT_SUCCESS;
}

//Creates data for skyline drawing, additionally returns gorilla positions
void ExamProject::initializeSkyline() {
    auto values = GeometricTools::GenerateSkylineCoordinates();
    //Deconstructing pair to make code more readable
    auto skylineCoords = values.first;
    auto gorillaPos = values.second;

    //Setting gorilla positions, excluding last buildings
    auto fG = gorillaPos[randomIntInRange(1, gorillaPos.size() / 2 - 1)];
    auto sG = gorillaPos[randomIntInRange(gorillaPos.size() / 2 + 1, gorillaPos.size() - 2)];
    gorillaPositions = std::make_pair(glm::vec3(fG.first, fG.second, 0.0), glm::vec3(sG.first, sG.second, 0.0));

    //Generating topology, number of rectangles is vertices / 216 (numer of floats per rectangle)
    auto skylineTopology = GeometricTools::GenerateSkylineTopology(skylineCoords.size() / 216);

    skylineVAO = new VertexArray();
    BufferLayout layout = {
        {ShaderDataType::Float3, "position"},
        {ShaderDataType::Float, "color"},
        {ShaderDataType::Float2, "texCoords"},
        {ShaderDataType::Float3, "normals"}
    };

    skylineVBO = new VertexBuffer(skylineCoords.data(), skylineCoords.size() * sizeof(float));
    skylineEBO = new IndexBuffer(skylineTopology.data(), skylineTopology.size());

    skylineVAO->AddBuffer(*skylineVBO, layout);

    skylineShader = new Shader(slVertexShader, slFragmentShader);

    //Creating boxes for collision
    for(int i = 0; i < skylineCoords.size(); i += 216) {
        //These two points are enough to calculate rectangle area
        skylineCollisionBoxes.push_back(glm::vec2(skylineCoords[i], skylineCoords[i + 1])); //Bottom left
        skylineCollisionBoxes.push_back(glm::vec2(skylineCoords[i + 27], skylineCoords[i + 28])); //top right
    }
}

void ExamProject::initializeGorillas() {
    gorillaVAO = new VertexArray();
    BufferLayout layout = {
        {ShaderDataType::Float3, "position"},
        {ShaderDataType::Float3, "i_normal"}
    };

    gorillaVBO = new VertexBuffer(GeometricTools::UnitCube3D24WNormals.data(), GeometricTools::UnitCube3D24WNormals.size() * sizeof(float));
    gorillaEBO = new IndexBuffer(GeometricTools::UnitCube3DTopologyTriangles24.data(), GeometricTools::UnitCube3DTopologyTriangles24.size());
    gorillaVAO->AddBuffer(*gorillaVBO, layout);

    gorillaShader = new Shader(goVertexShader, goFragmentShader);
}

void ExamProject::initializeSun() {
    sunVAO = new VertexArray();
    BufferLayout layout = {
        {ShaderDataType::Float3, "position"}
    };

    auto sphereCoords = GeometricTools::GenerateSphereCoordinates(10, 10);
    auto sphereTopology = GeometricTools::GenerateShpereTopology(10, 10);

    sunVBO = new VertexBuffer(sphereCoords.data(), sphereCoords.size() * sizeof(float));
    sunEBO = new IndexBuffer(sphereTopology.data(), sphereTopology.size());
    sunVAO->AddBuffer(*sunVBO, layout);

    sunShader = new Shader(sunVertexShader, sunFragmentShader);
}

void ExamProject::initializeCoconut() {
    coconutVAO = new VertexArray();
    BufferLayout layout = {
        {ShaderDataType::Float3, "position"}
    };

    auto sphereCoords = GeometricTools::GenerateSphereCoordinates(10, 10);
    auto sphereTopology = GeometricTools::GenerateShpereTopology(10, 10);

    coconutVBO = new VertexBuffer(sphereCoords.data(), sphereCoords.size() * sizeof(float));
    coconutEBO = new IndexBuffer(sphereTopology.data(), sphereTopology.size());
    coconutVAO->AddBuffer(*coconutVBO, layout);

    coconutShader = new Shader(cnVertexShader, cnFragmentShader);
}

void ExamProject::initializeLines() {
    float verticesAngle[] = {
        -1.0f, 0.0f, 0.9, 0.9, 0.9,
        1.0f, 0.0f, 0.9, 0.9, 0.9
    };

    float verticesStrength[] = {
        -0.9f, 0.0f, 0.9, 0.3, 0.1,
        0.9f, 0.0f, 0.9, 0.3, 0.1
    };

    angleIndicatorVAO = new VertexArray;
    strengthIndicatorVAO = new VertexArray;
    BufferLayout layout = {
        {ShaderDataType::Float2, "position"},
        {ShaderDataType::Float3, "color"}
    };
    angleIndicatorVBO = new VertexBuffer(verticesAngle, 10 * sizeof(float));
    strengthIndicatorVBO = new VertexBuffer(verticesStrength, 10 * sizeof(float));
    angleIndicatorVAO->AddBuffer(*angleIndicatorVBO, layout);
    strengthIndicatorVAO->AddBuffer(*strengthIndicatorVBO, layout);

    lineShader = new Shader(lVertexShader, lFragmentShader);
}

void ExamProject::initializeTextures() {
    tManager = TextureManager::GetInstance();
    tManager->LoadCubeMapRGBA("gorillaT", TEXTURES_DIR "gorilla_texture.png", 1);
    tManager->LoadTexture2DRGBA("buildingT", TEXTURES_DIR "building_texture.png", 0);
}

unsigned int ExamProject::Run() {
    //Camera creation
    PerspectiveCamera::Frustrum cameraFurstum = {45.0f, 800.0f, 640.0f, 0.1f, 100.0f};
    camera = new PerspectiveCamera(
        cameraFurstum, 
        glm::vec3(0.0f, 0.0f, 1.8f), //Position
        glm::vec3(0.0f, 0.0f, 0.0f),  //Look-at
        glm::vec3(0.0f, 1.0f, 0.0f)   //Up-vector
    );
    camOriginalPos = camera->GetPosition(); //Getting the original position of the camera


    //Gorilla matrixes
    glm::mat4 gorillaModelML = glm::mat4(1.0f);
    gorillaModelML = glm::translate(gorillaModelML, gorillaPositions.first + glm::vec3(0.0f, .05f, 0.0f));
    gorillaModelML = glm::scale(gorillaModelML, glm::vec3(0.1f));

    glm::mat4 gorillaModelMR = glm::mat4(1.0f);
    gorillaModelMR = glm::translate(gorillaModelMR, gorillaPositions.second + glm::vec3(0.0f, .05f, 0.0f));
    gorillaModelMR = glm::scale(gorillaModelMR, glm::vec3(0.1f));
    
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    float lastTime = 0.0f;

    while(!glfwWindowShouldClose(m_window)) {
        glfwPollEvents();
        RenderCommands::Clear();

        camera->SetPosition(camOriginalPos + camDistanceMoved);
        //Allowing the player to just look wherever they turn
        auto lookAt = getCameraLookAt();
        
        camera->SetLookAt(lookAt);

        float currentTime = glfwGetTime();
        float delta = currentTime - lastTime;
        
        //Is sun movement is toggled, we update that
        if(moveSun) {
            updateDayTime(delta);
        }

        if(logic.throwCoconut) {
            passedTime += delta;
        }

        lastTime = currentTime;

        auto res = processInput(delta);
        if(res == -1) { //Reset call
            return 2;
        }

        if(textures) {
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        } else {
            glDisable(GL_BLEND);
        }

        sunVAO->Bind();
        sunVBO->Bind();
        sunEBO->Bind();
        sunShader->Bind();

        glm::mat4 sunModelM = glm::mat4(1.0f);
        sunModelM = glm::translate(sunModelM, sunPos);
        sunModelM = glm::scale(sunModelM, glm::vec3(0.15f));
        sunShader->setUniformMat4f("u_model", sunModelM);
        sunShader->setUniformMat4f("u_projection", camera->GetProjectionMatrix());
        sunShader->setUniformMat4f("u_view", camera->GetViewMatrix());
        sunShader->setUniform1f("u_ambS", ambientStrength);
        RenderCommands::DrawIndexed(sunEBO->GetCount());

        
        lineShader->Bind();
        lineShader->setUniformMat4f("u_projection", camera->GetProjectionMatrix());
        lineShader->setUniformMat4f("u_view", camera->GetViewMatrix());

        if(!logic.pause) {
            angleIndicatorVAO->Bind();
            angleIndicatorVBO->Bind();

            //Placing the indicator at difference place depending on whos turn it is 
            glm::mat4 aiModelM = glm::mat4(1.0f);
            if(logic.leftTurn) {
                rotateAroundPoint(aiModelM, gorillaPositions.first + glm::vec3(0.0f, .05f, 0.0f));

                aiModelM = glm::translate(aiModelM, gorillaPositions.first + glm::vec3(0.17f, .05f, 0.0f));
                aiModelM = glm::scale(aiModelM, glm::vec3(0.1f));
            } else {
                rotateAroundPoint(aiModelM, gorillaPositions.second + glm::vec3(0.0f, .05f, 0.0f));

                aiModelM = glm::translate(aiModelM, gorillaPositions.second + glm::vec3(-0.17f, .05f, 0.0f));
                aiModelM = glm::scale(aiModelM, glm::vec3(0.1f));
            }
            lineShader->setUniformMat4f("u_model", aiModelM);
            lineShader->setUniform1i("u_sl", false);
            glDrawArrays(GL_LINES, 0, 2);
        }

        if(logic.throwStrength > 0.0 && spacebarPressed) {
            strengthIndicatorVAO->Bind();
            strengthIndicatorVBO->Bind();

            glm::mat4 siModelM = glm::mat4(1.0f);
            siModelM = glm::translate(siModelM, glm::vec3(0.0, -0.9, 0.3));
            if(logic.throwStrength < 1.0) {
                siModelM = glm::scale(siModelM, glm::vec3((1.0 * logic.throwStrength)));
            }

            lineShader->setUniformMat4f("u_model", siModelM);
            lineShader->setUniform1i("u_sl", true); //We want to show it on screen no matter position
            glDrawArrays(GL_LINES, 0, 2);
        }

        if(logic.throwCoconut) {
            coconutVAO->Bind();
            coconutVBO->Bind();
            coconutEBO->Bind();
            coconutShader->Bind();

            coconutShader->setUniformMat4f("u_model", coconutMatrix);
            coconutShader->setUniformVec3f("u_movement", calculatePosition());
            coconutShader->setUniform1f("u_ambS", ambientStrength);
            coconutShader->setUniform1f("u_diffS", diffuseStrength);
            coconutShader->setUniform1f("u_specS", specularStrength);
            coconutShader->setUniformVec3f("u_lightPos", sunPos);
            coconutShader->setUniformMat4f("u_projection", camera->GetProjectionMatrix());
            coconutShader->setUniformMat4f("u_view", camera->GetViewMatrix());

            checkCollision(gorillaModelML, gorillaModelMR);

            RenderCommands::DrawIndexed(coconutEBO->GetCount());
        }

        gorillaVAO->Bind();
        gorillaVBO->Bind();
        gorillaEBO->Bind();
        gorillaShader->Bind();
        gorillaShader->setUniform1i("u_gTexture", tManager->GetUnitByName("gorillaT"));
        gorillaShader->setUniform1i("u_shouldTexture", textures);
        gorillaShader->setUniform1f("u_ambS", ambientStrength);
        gorillaShader->setUniform1f("u_diffS", diffuseStrength);
        gorillaShader->setUniform1f("u_specS", specularStrength);
        gorillaShader->setUniformVec3f("u_lightPos", sunPos);
        gorillaShader->setUniformMat4f("u_projection", camera->GetProjectionMatrix());
        gorillaShader->setUniformMat4f("u_view", camera->GetViewMatrix());

        if(!deadLeft) {
            gorillaShader->setUniformMat4f("u_model", gorillaModelML);
            RenderCommands::DrawIndexed(gorillaEBO->GetCount());
        }

        if(!deadRight) {
            gorillaShader->setUniformMat4f("u_model", gorillaModelMR);
            RenderCommands::DrawIndexed(gorillaEBO->GetCount());
        }
        
        
        skylineVAO->Bind();
        skylineVBO->Bind();
        skylineEBO->Bind();
        skylineShader->Bind();
        skylineShader->setUniform1i("u_bTexture", tManager->GetUnitByName("buildingT"));
        skylineShader->setUniform1i("u_shouldTexture", textures);
        skylineShader->setUniform1f("u_ambS", ambientStrength);
        skylineShader->setUniform1f("u_diffS", diffuseStrength);
        skylineShader->setUniform1f("u_specS", specularStrength);
        skylineShader->setUniformVec3f("u_lightPos", sunPos);
        skylineShader->setUniformMat4f("u_projection", camera->GetProjectionMatrix());
        skylineShader->setUniformMat4f("u_view", camera->GetViewMatrix());

        RenderCommands::DrawIndexed(skylineEBO->GetCount());

        glfwSwapBuffers(m_window);
    }

    return EXIT_SUCCESS;
}

int ExamProject::processInput(float delta) {
    //Restart
    if(glfwGetKey(m_window, GLFW_KEY_P) == GLFW_PRESS) {
        return -1;
    }

    //Angle
    if(glfwGetMouseButton(m_window, GLFW_MOUSE_BUTTON_1) == GLFW_PRESS && !logic.pause) {
        logic.throwDegree += 0.2f;
        if(logic.throwDegree >= 360.0) {
            logic.throwDegree = 0.0;
        }
    }
    if(glfwGetMouseButton(m_window, GLFW_MOUSE_BUTTON_2) == GLFW_PRESS && !logic.pause) {
        logic.throwDegree -= 0.2f;
        if(logic.throwDegree <= -360.0) {
            logic.throwDegree = 0.0;
        }
    }

    //Throw
    if(glfwGetKey(m_window, GLFW_KEY_SPACE) == GLFW_PRESS && !logic.pause) {
        if(logic.throwStrength < 1.0) {
            logic.throwStrength += 0.004f;
        }
        spacebarPressed = true;
    } else if(glfwGetKey(m_window, GLFW_KEY_SPACE) == GLFW_RELEASE && spacebarPressed) { 
        //Initializing coconut matrix
        if(logic.leftTurn) {
            coconutMatrix = glm::translate(coconutMatrix, gorillaPositions.first + glm::vec3(0.0, 0.05, 0.0));
            coconutMatrix = glm::scale(coconutMatrix, glm::vec3(coconutScale));
            startingPos = gorillaPositions.first + glm::vec3(0.0, 0.05, 0.0);
        } else {
            coconutMatrix = glm::translate(coconutMatrix, gorillaPositions.second + glm::vec3(0.0, 0.05, 0.0));
            coconutMatrix = glm::scale(coconutMatrix, glm::vec3(coconutScale));
            startingPos = gorillaPositions.second + glm::vec3(0.0, 0.05, 0.0);
        }
        
        spacebarPressed = false;
        logic.throwCoconut = true;
        logic.pause = true;
    }

    //texture toggle
    if (glfwGetKey(m_window, GLFW_KEY_T) == GLFW_PRESS) {
        if (!texturesPressed) {
            textures = !textures;
            texturesPressed = true;
        }
    } else if (glfwGetKey(m_window, GLFW_KEY_T) == GLFW_RELEASE) {
        texturesPressed = false;
    }

    //day-night toggle
    if(glfwGetKey(m_window, GLFW_KEY_L) == GLFW_PRESS) {
        if(!sunPressed) {
            moveSun = !moveSun;
            sunPressed = true;
        }
    } else if(glfwGetKey(m_window, GLFW_KEY_L) == GLFW_RELEASE) {
        sunPressed = false;
    }

    //Camera controlls
    if(glfwGetKey(m_window, GLFW_KEY_W) == GLFW_PRESS) {
        camDistanceMoved.z -= 1.0 * delta;
    }
    if(glfwGetKey(m_window, GLFW_KEY_S) == GLFW_PRESS) {
        camDistanceMoved.z += 1.0 * delta;
    }
    if(glfwGetKey(m_window, GLFW_KEY_A) == GLFW_PRESS) {
        camDistanceMoved.x -= 1.0 * delta;
    }
    if(glfwGetKey(m_window, GLFW_KEY_D) == GLFW_PRESS) {
        camDistanceMoved.x += 1.0 * delta;
    }
    if(glfwGetKey(m_window, GLFW_KEY_Q) == GLFW_PRESS) {
        camDistanceMoved.y -= 1.0 * delta;
    }
    if(glfwGetKey(m_window, GLFW_KEY_E) == GLFW_PRESS) {
        camDistanceMoved.y += 1.0 * delta;
    }
    if(glfwGetKey(m_window, GLFW_KEY_Z) == GLFW_PRESS) {
        camRotationY -= 25.0 * delta;
    }
    if(glfwGetKey(m_window, GLFW_KEY_X) == GLFW_PRESS) {
        camRotationY += 25.0 * delta;
    }
    if(glfwGetKey(m_window, GLFW_KEY_R) == GLFW_PRESS) {
        camRotationX -= 25.0 * delta;
    }
    if(glfwGetKey(m_window, GLFW_KEY_F) == GLFW_PRESS) {
        camRotationX += 25.0 * delta;
    }

    return 0;
}

void ExamProject::checkCollision(glm::mat4 l, glm::mat4 r) {
    //Calculating coconut center
    auto currentPos = glm::vec3(coconutMatrix * glm::vec4((startingPos + calculatePosition()), 1.0));
    //Radius of the coconut is 0.05 (original radius * scale, i.e. 1.0 * 0.05), i.e. the scale
    
    //Checking for collision with buildings
    if(!exitingBody) { //This prevents som bugs where collision triggers in the second of throwing
        for(int i = 0; i < skylineCollisionBoxes.size(); i += 2) {
            auto tPos1 = glm::vec3(skylineCollisionBoxes[i], 0.0);
            auto tPos2 = glm::vec3(skylineCollisionBoxes[i + 1], 0.0);

            auto closest = glm::clamp(currentPos, tPos1, tPos2);
            float distance = glm::distance(currentPos, closest);

            if(distance <= coconutScale) {
                changeTurn();
                return;
            }
        }
    }

    //Checking for collision with gorillas
    //Length of sides for the gorilla squares is 1.0 * its scale, i.e. 0.1. We can use this to find the corners 
    auto bottomLeftL = (glm::vec2(gorillaPositions.first) - glm::vec2(0.05, 0.05)); //We do not care about the z axis
    auto topRightL = (glm::vec2(gorillaPositions.first) + glm::vec2(0.05, 0.05));
    auto bottomLeftR = (glm::vec2(gorillaPositions.second) - glm::vec2(0.05, 0.05)); 
    auto topRightR = (glm::vec2(gorillaPositions.second) + glm::vec2(0.05, 0.05));

    auto tBottomLeftL = l * glm::vec4(bottomLeftL, 0.0, 1.0);
    auto tTopRightL = l * glm::vec4(topRightL, 0.0, 1.0);
    auto tBottomLeftR = r * glm::vec4(bottomLeftR, 0.0, 1.0);
    auto tTopRightR = r * glm::vec4(topRightR, 0.0, 1.0);


    auto closestL = glm::clamp(currentPos, glm::vec3(tBottomLeftL), glm::vec3(tTopRightL));
    float distanceL = glm::distance(currentPos, closestL);

    if(distanceL <= coconutScale) {
        if(!logic.leftTurn) {
            loss(true);
            return;
        }
        //Not registering self hit before first body exit
        if(logic.leftTurn && !exitingBody) {
            loss(true);
            return;
        }
    } else if(exitingBody && logic.leftTurn) {
        exitingBody = false;
    }

    auto closestR = glm::clamp(currentPos, glm::vec3(tBottomLeftR), glm::vec3(tTopRightR));
    float distanceR = glm::distance(currentPos, closestR);

    if(distanceR <= coconutScale) {
        if(logic.leftTurn) {
            loss(false);
            return;
        }
        
        if(!logic.leftTurn && !exitingBody) {
            loss(false);
            return;
        }
    } else if(exitingBody && !logic.leftTurn) {
        exitingBody = false;
    }

    //If out of bonds by too much we change turn
    if((currentPos.x > 1.5 || currentPos.x < -1.5) || (currentPos.y > 1.5 || currentPos.y < -1.5)) {
        changeTurn();
        return;
    }
}

void ExamProject::loss(bool left) {
    if(left) {
        deadLeft = true;
    } else {
        deadRight = true;
    }

    //Stopping game
    logic.pause = true;
}

//Resets all throw related variables, moves to next turn and unpauses the game
void ExamProject::changeTurn() {
    if(deadLeft || deadRight) {
        logic.throwCoconut = false;
        return;
    }

    logic.throwCoconut = false;
    logic.throwDegree = 0.0;
    logic.throwStrength = 0.0;
    coconutMatrix = glm::mat4(1.0);
    passedTime = 0.0;
    exitingBody = true;

    logic.leftTurn = !logic.leftTurn;

    logic.pause = false;
}

glm::vec3 ExamProject::calculatePosition() {
    float radians = glm::radians(logic.throwDegree);

    float velocity = 20.0 * logic.throwStrength;
    
    //If right's turn, move everything the other way
    if(!logic.leftTurn) {
        radians *= -1;
        velocity *= -1;
    }

    float x = velocity * cos(radians) * passedTime;
    float y = velocity * sin(radians) * passedTime - 0.5f * 9.0 * passedTime * passedTime;
    
    return glm::vec3(x, y, 0.0f);
}

void ExamProject::updateDayTime(float timePassed) {
    //Operating on "24h" "clock"
    float maxTime = 24.0f;

    dayTime += (maxTime / maxTime) * timePassed;

    //reset time after 24
    if (dayTime >= maxTime) {
        dayTime = 0.0;
    }

    //Using some math for a "bent" movement on sky
    sunPos = glm::vec3(((2.0/24.0) * dayTime) - 1, 0.8 - (1.0/720.0 * (dayTime - 12) * (dayTime - 12)), 0.0);
    
    //Ajusting ambeint and other light strength
    float v;
    if(dayTime <= 12.0) {
        float strength = ((0.3 / 12.0) * dayTime) + 0.35;
        ambientStrength = strength;
        diffuseStrength = strength;
        specularStrength = strength;
        v = ((0.2 / 12.0) * dayTime);
    } else {
        float strength = -((0.3 / 12.0) * (dayTime - 12.0)) + 0.65;
        ambientStrength = strength;
        diffuseStrength = strength;
        specularStrength = strength;
        v = -((0.2 / 12.0) * (dayTime - 12.0)) + 0.2;
    }

    //Adjusting background
    RenderCommands::SetClearColor(0.0 + v, 0.1 + v, 0.5 + v, 1.0);
}

void ExamProject::rotateAroundPoint(glm::mat4 &model, glm::vec3 point) {
    glm::mat4 rotationMatrix = glm::mat4(1.0f);
    
    rotationMatrix = glm::translate(rotationMatrix, glm::vec3(point.x, point.y, 0.0));
    
    float radians = 0.0;
    if(logic.leftTurn) {
        radians = glm::radians(logic.throwDegree);
    } else {
        radians = -glm::radians(logic.throwDegree);
    }
    
    rotationMatrix = glm::rotate(rotationMatrix, radians, glm::vec3(0.0f, 0.0f, 1.0f));
    
    rotationMatrix = glm::translate(rotationMatrix, glm::vec3(-point.x, -point.y, 0.0));
    
    model *= rotationMatrix;
}

glm::vec3 ExamProject::getCameraLookAt() {
    auto lookat = camera->GetPosition() + glm::vec3(0.0, 0.0, -1.0);
    
    float radiansX = glm::radians(camRotationX);
    float radiansY = glm::radians(camRotationY);

    auto rotationX = glm::rotate(glm::mat4(1.0), radiansX, glm::vec3(1.0f, 0.0f, 0.0f));
    auto rotationY = glm::rotate(glm::mat4(1.0), radiansY, glm::vec3(0.0f, 1.0f, 0.0f));

    return glm::vec3(rotationX * rotationY * glm::vec4(lookat, 1.0));
}