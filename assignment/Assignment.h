#ifndef __ASSIGNMENT_H_
#define __ASSIGNMENT_H_

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <VertexArray.h>
#include <IndexBuffer.h>
#include "resources/CubeShader.h"
#include "GLFWApplication.h"
#include "RenderCommands.h"
#include "Shader.h"
#include "GeometricTools.h"
#include "resources/verfrag.h"
#include "PerspectiveCamera.h"
#include "TextureManager.h"

class AssignmentClass : public GLFWApplication {
    public:
    AssignmentClass(const std::string& name, int width, int height) 
    : GLFWApplication(name, width, height) {
    }

    ~AssignmentClass() {
        delete boardBuffer;
        delete boardIndex;
    }

    virtual unsigned Init() override {
        if (GLFWApplication::Init() != 0) return EXIT_FAILURE;

        initializeBoard();
        initializeCubes();
        setupShader();
        initializeTexture();
        RenderCommands::SetClearColor(0.7, 0.7, 0.7, 1.0);

        return EXIT_SUCCESS;
    };
    
    virtual unsigned Run() override {
        //STARTUP OPERATONS NEEDED IN THE Run CONTEXT
        //State management to register only one click per button press
        bool upPressed = false;
        bool downPressed = false;
        bool leftPressed = false;
        bool rightPressed = false;
        bool enterPressed = false;
        cursorPos = glm::vec2(0.0f);

        glm::mat4 chessboardModelMatrix = glm::mat4(1.0f);

        glm::vec3 scaleFactors(2.0f, 2.0f, 2.0f);  // Scaling
        chessboardModelMatrix = glm::scale(chessboardModelMatrix, scaleFactors);

        float rotationAngle = glm::radians(90.0f);  // Rotating on x
        glm::vec3 rotationAxis(-1.0f, 0.0f, 0.0f);
        chessboardModelMatrix = glm::rotate(chessboardModelMatrix, rotationAngle, rotationAxis);

        glm::vec3 translationVector(0.0f, 0.75f, -0.35f); // Translating
        chessboardModelMatrix = glm::translate(chessboardModelMatrix, translationVector);

        // Getting the board center after the transformations
        glm::vec3 originalCenter(0.0f, 0.0f, 0.0f); //board center originally
        glm::vec4 transformedCenter = chessboardModelMatrix * glm::vec4(originalCenter, 1.0f); // Corrected vec4 construction

        // Setting up the camera
        PerspectiveCamera::Frustrum cameraFurstum = {45.0f, 800.0f, 640.0f, 0.1f, 100.0f};
        camera = new PerspectiveCamera(
            cameraFurstum, 
            glm::vec3(0.0f, 2.0f, 5.0f), //Position
            glm::vec3(0.0f, 0.0f, 0.0f),  //Look-at
            glm::vec3(0.0f, 1.0f, 0.0f)   //Up-vector
        );
        originalPos = camera->GetPosition(); //Getting the original position of the camera

        //Setting up grid navigation variables
        auto gridPoints = GeometricTools::GetGridCellCenters<8,8>();
        std::vector<glm::vec3> transformedGridPoints;
        for (const auto& point : gridPoints) { //Applying to board transformations to the points
            glm::vec4 originalPoint(point.first, point.second, 0.075f, 1.0f); //slightly up
            
            glm::vec4 transformedPoint = chessboardModelMatrix * originalPoint;
            
            transformedGridPoints.push_back(glm::vec3(transformedPoint)); //store as vec3
        }

        //2 = black piece, 0 = no piece, 1 = white piece 
        int cb[] = {
            2, 2, 2, 2, 2, 2, 2, 2,
            2, 2, 2, 2, 2, 2, 2, 2,
            0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 0, 0, 0, 0, 0,
            1, 1, 1, 1, 1, 1, 1, 1,
            1, 1, 1, 1, 1, 1, 1, 1
        };
        chessboard = cb;
        
        //Enabling deph so that elements are shown in correct sequence
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        while(!glfwWindowShouldClose(m_window)) {
            glfwPollEvents();
            RenderCommands::Clear();
            
            //Camera updates 
            updateCameraRotation(transformedCenter);
            updateCameraZoom(transformedCenter);

            if(blend) {
                glEnable(GL_BLEND);
                glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            } else {
                glDisable(GL_BLEND);
            }

            //Drawing the board
            boardArray->Bind();
            boardIndex->Bind();
            boardShader->Bind();
            //Applying camera perpective and board transformations
            boardShader->setUniformVec2f("u_cursorCoords", cursorPos);
            boardShader->setUniformMat4f("u_projection", camera->GetProjectionMatrix());
            boardShader->setUniformMat4f("u_view", camera->GetViewMatrix());
            boardShader->setUniformMat4f("u_model", chessboardModelMatrix);
            boardShader->setUniform1i("u_boardTexture", textureMan->GetUnitByName("boardTexture"));
            boardShader->setUniform1i("u_blend", blend);
            boardShader->setUniformVec3f("u_camPos", camera->GetPosition());
            RenderCommands::DrawIndexed(boardIndex->GetCount());

            // Drawing cubes
            cubeArray->Bind();
            cubeIndex->Bind();
            cubeShader->Bind();
            //Applying camera transformations
            cubeShader->setUniformMat4f("u_projection", camera->GetProjectionMatrix());
            cubeShader->setUniformMat4f("u_view", camera->GetViewMatrix());
            cubeShader->setUniform1i("u_blend", blend);
            cubeShader->setUniform1i("u_pieceTexture", textureMan->GetUnitByName("pieceTexture"));
            cubeShader->setUniformVec3f("u_camPos", camera->GetPosition());

            //Drawing cubes where a piece is present on the board
            for(int i = 0; i < 64; i++) {
                //Nothing present? Nothing to be done, continue
                if(chessboard[i] == 0) {
                    continue;
                }
                
                //Scaling the cube, and moving it to the point
                float cubeScale = 0.2f;
                glm::mat4 cubeModelM = glm::mat4(1.0f);
                cubeModelM = glm::translate(cubeModelM, transformedGridPoints[i]);
                cubeModelM = glm::scale(cubeModelM, glm::vec3(cubeScale));
                cubeShader->setUniformMat4f("u_model", cubeModelM);

                //Setting color based on value in chessboard array
                glm::vec3 color;
                if(chessboard[i] == 1) {
                    color = glm::vec3(1.0f, 0.f, 0.f);
                } else {
                    color = glm::vec3(0.0f, 0.f, 1.f);
                }

                //Green on selection hover
                int index = cursorPos.x * 8 + cursorPos.y;
                if(i == index) {
                    color = glm::vec3(0.f, 1.f, 0.f);
                }
                //Purple on selection
                if(i == selectedUnitIndex) {
                    color = glm::vec3(0.f, 0.2, 0.5f);
                }

                cubeShader->setUniformVec3f("u_color", color);

                RenderCommands::DrawIndexed(cubeIndex->GetCount());
            }

            int returnedValue = processInput(upPressed, downPressed, leftPressed, rightPressed, enterPressed);
            if(returnedValue == -1) {
                return 0;
            }

            glfwSwapBuffers(m_window);
        }

        return 0;
    };

    private:
    //Textures
    bool blend = false;
    bool blendPressed = false;
    TextureManager* textureMan;

    //Board related variables
    VertexArray* boardArray;
    VertexBuffer* boardBuffer;
    IndexBuffer* boardIndex;
    Shader* boardShader;
    glm::vec2 cursorPos;
    int* chessboard;

    // Cube related variables
    VertexArray* cubeArray;
    VertexBuffer* cubeBuffer;
    IndexBuffer* cubeIndex;
    Shader* cubeShader;
    int selectedUnitIndex = -1;  // -1 means no unit selected

    //Camera related variables
    PerspectiveCamera* camera;
    glm::vec3 originalPos;
    float cameraRotation = 0.0f;
    float cameraZoom = 0.0f;

    int processInput(bool &upPressed, bool &downPressed, bool &leftPressed, bool &rightPressed, bool &enterPressed) {
        //Handling exit
        if(glfwGetKey(m_window, GLFW_KEY_Q) == GLFW_PRESS) {
            return -1;
        }

        // Unit selection logic (press Enter to select a unit)
        if (glfwGetKey(m_window, GLFW_KEY_ENTER) == GLFW_PRESS) {
            if (!enterPressed) {
                if (selectedUnitIndex == -1) { //If none selected, handle selection
                    int selectedTile = cursorPos.x * 8 + cursorPos.y;
                    if (selectedTile >= 0 && selectedTile < 64 && chessboard[selectedTile] != 0) {
                        selectedUnitIndex = selectedTile;
                    }
                } else { //otherwise handle movment
                    int target = cursorPos.x * 8 + cursorPos.y;

                    if(target != selectedUnitIndex && chessboard[target] == 0) {
                        chessboard[target] = chessboard[selectedUnitIndex];
                        chessboard[selectedUnitIndex] = 0;
                    }


                    selectedUnitIndex = -1;
                }

                enterPressed = true;
            } 
        } else if (glfwGetKey(m_window, GLFW_KEY_ENTER) == GLFW_RELEASE) {
            enterPressed = false;
        }

        //Handling tile selection
        if (glfwGetKey(m_window, GLFW_KEY_UP) == GLFW_PRESS) {
            if (!upPressed) { //If first frame of press, we handle logic
                if(cursorPos.x + 1 < 8) {
                    cursorPos.x += 1;
                }
                upPressed = true; //and set flag to true
            } //Then on next frames the button will not handle logic, until release
        } else if (glfwGetKey(m_window, GLFW_KEY_UP) == GLFW_RELEASE) {
            upPressed = false;
        }
        //This logic is repeated for each arrow key
        if (glfwGetKey(m_window, GLFW_KEY_DOWN) == GLFW_PRESS) {
            if (!downPressed) {
                if(cursorPos.x - 1 > -1) {
                    cursorPos.x -= 1;
                }
                downPressed = true;
            }
        } else if (glfwGetKey(m_window, GLFW_KEY_DOWN) == GLFW_RELEASE) {
            downPressed = false;
        }

        if (glfwGetKey(m_window, GLFW_KEY_LEFT) == GLFW_PRESS) {
            if (!leftPressed) {
                if(cursorPos.y - 1 > -1) {
                    cursorPos.y -= 1;
                }
                leftPressed = true;
            }
        } else if (glfwGetKey(m_window, GLFW_KEY_LEFT) == GLFW_RELEASE) {
            leftPressed = false;
        }

        if (glfwGetKey(m_window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
            if (!rightPressed) {
                if(cursorPos.y + 1 < 8) {
                    cursorPos.y += 1;
                }
                rightPressed = true;
            }
        } else if (glfwGetKey(m_window, GLFW_KEY_RIGHT) == GLFW_RELEASE) {
            rightPressed = false;
        }

        //Handling blend
        if (glfwGetKey(m_window, GLFW_KEY_T) == GLFW_PRESS) {
            if (!blendPressed) {
                blend = !blend;
                blendPressed = true;
            }
        } else if (glfwGetKey(m_window, GLFW_KEY_T) == GLFW_RELEASE) {
            blendPressed = false;
        }


        //Handling camera rotation input
        if(glfwGetKey(m_window, GLFW_KEY_L) == GLFW_PRESS) {
            cameraRotation += 0.1f;
        }
        else if(glfwGetKey(m_window, GLFW_KEY_H) == GLFW_PRESS) {
            cameraRotation -= 0.1f;
        }
        //Handling camera zoom input
        if(glfwGetKey(m_window, GLFW_KEY_P) == GLFW_PRESS) {
            if(cameraZoom > -4.0) { //The border values were chosen arbitrary, they looked natrual
                cameraZoom -= 0.01f;
            }
        }
        if(glfwGetKey(m_window, GLFW_KEY_0) == GLFW_PRESS) {
            if(cameraZoom < 4.0) {
                cameraZoom += 0.01f;
            }
        }

        return 0;
    };

    void initializeBoard() {
        float aspectRatio = static_cast<float>(m_width) / static_cast<float>(m_height);
        auto gridVertices = GeometricTools::UnitGridGeometry2D<8, 8>(); // 8x8 grid for chessboard
        auto gridIndices = GeometricTools::UnitGridTopologyTriangles<8, 8>();

        BufferLayout layoutGrid = {
            {ShaderDataType::Float2, "position"},
            {ShaderDataType::Float2, "texCoords"}
        };

        boardArray = new VertexArray();
        boardBuffer = new VertexBuffer(gridVertices.data(), gridVertices.size() * sizeof(float));
        boardIndex = new IndexBuffer(gridIndices.data(), gridIndices.size());

        boardArray->AddBuffer(*boardBuffer, layoutGrid);
        
        
    }

    void initializeCubes() {
        BufferLayout layoutCube = {
            {ShaderDataType::Float3, "position"},
            {ShaderDataType::Float2, "texCoords"}
        };

        cubeArray = new VertexArray();
        cubeBuffer = new VertexBuffer(GeometricTools::UnitCubeVertices.data(), GeometricTools::UnitCubeVertices.size() * sizeof(float));
        cubeIndex = new IndexBuffer(GeometricTools::UnitCubeIndices.data(), GeometricTools::UnitCubeIndices.size());

        cubeArray->AddBuffer(*cubeBuffer, layoutCube);
    }

    void setupShader() {
        boardShader = new Shader(vertexShaderSrc, fragmentShaderSrc);
        cubeShader = new Shader(cubeVertexShaderSrc, cubeFragmentShaderSrc);
    }

    void initializeTexture() {
        textureMan = TextureManager::GetInstance();
        textureMan->LoadCubeMapRGBA("pieceTexture", TEXTURES_DIR "cube_texture.png", 1);
        textureMan->LoadTexture2DRGBA("boardTexture", TEXTURES_DIR "floor_texture.png", 0);
    }

    void updateCameraRotation(glm::vec3 target) {
        //Direction to camera
        glm::vec3 direction = originalPos - target;

        //Creating rotation matrix
        glm::mat4 rotationMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(cameraRotation), glm::vec3(0.0f, 1.0f, 0.0f));

        //Applying rotation
        glm::vec4 rotatedDirection = rotationMatrix * glm::vec4(direction, 1.0f);

        //Updating camera
        camera->SetPosition(target + glm::vec3(rotatedDirection));
        camera->SetLookAt(target); 
    }

    void updateCameraZoom(glm::vec3 target) {
        //get direction
        glm::vec3 direction = camera->GetPosition() - target;

        //Get the distance
        float distance = glm::length(direction);

        //update the distance
        distance += cameraZoom;

        //calculate new position
        glm::vec3 newPosition = target + glm::normalize(direction) * distance;

        // Update the camera position
        camera->SetPosition(newPosition);
        camera->SetLookAt(target); // Ensure the camera continues to look at the target
    }
};

#endif //__ASSIGNMENT_H_