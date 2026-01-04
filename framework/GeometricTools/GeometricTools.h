#ifndef GEOMETRICTOOLS_H
#define GEOMETRICTOOLS_H

#include <vector>
#include <array>
#include <cmath>

namespace GeometricTools {

    constexpr std::array<float, 3*2> UnitTriangle2D = {
        -0.5f, -0.5f,
        0.5f, -0.5f,
        0.0f, 0.5f
    };
    constexpr std::array<float, 3*2*2> UnitSquare2D = {
        -0.5f, -0.5f,
         0.5f, -0.5f,
        -0.5f,  0.5f,

         0.5f, -0.5f,
         0.5f,  0.5f,
        -0.5f,  0.5f
    };

    // Function to generate vertices for a unit grid with variable divisions
    template<int XDivisions, int YDivisions>
std::vector<float> UnitGridGeometry2D() {
    std::vector<float> vertices;
    float stepX = 2.0f / XDivisions; // Step size for X
    float stepY = 2.0f / YDivisions; // Step size for Y

    for (int x = 0; x <= XDivisions; ++x) {
        for (int y = 0; y <= YDivisions; ++y) {
            float posX = -1.0f + x * stepX; // Normalize X position
            float posY = -1.0f + y * stepY; // Normalize Y position

            vertices.push_back(posX); // Vertex X
            vertices.push_back(posY); // Vertex Y
            vertices.push_back((float)x / XDivisions); // Texture coordinate U
            vertices.push_back((float)y / YDivisions); // Texture coordinate V
        }
    }

    return vertices;
}

template<int XDivisions, int YDivisions>
std::vector<unsigned int> UnitGridTopologyTriangles() {
    std::vector<unsigned int> indices;

    for (int x = 0; x < XDivisions; ++x) {
        for (int y = 0; y < YDivisions; ++y) {
            int start = y * (XDivisions + 1) + x;

            // First triangle
            indices.push_back(start);
            indices.push_back(start + 1);
            indices.push_back(start + (XDivisions + 1));

            // Second triangle
            indices.push_back(start + 1);
            indices.push_back(start + (XDivisions + 1) + 1);
            indices.push_back(start + (XDivisions + 1));
        }
    }

    return indices;
}

    //Getting the center of each cell
    template<int XDivisions, int YDivisions>
    std::vector<std::pair<float, float>> GetGridCellCenters() {
        std::vector<std::pair<float, float>> centers;
        float stepX = 2.0f / XDivisions; 
        float stepY = 2.0f / YDivisions;

        for (int x = 0; x < XDivisions; ++x) {
            for (int y = 0; y < YDivisions; ++y) {
                //Getting center coordinate
                float centerX = -1.0f + (x + 0.5f) * stepX; 
                float centerY = -1.0f + (y + 0.5f) * stepY;

                centers.emplace_back(centerX, centerY); //adding to the vector
            }
        }

        return centers;
    }

    std::pair<std::vector<float>, std::vector<std::pair<float, float>>> GenerateSkylineCoordinates() {
        std::vector<float> skyline;
        std::vector<std::pair<float, float>> gorillaPos; //Stores possible gorilla positions
        
        float step = 0.02f;
        float progress = -1.0f;

        while(progress < 1.0f) {
            int width = 7 + (rand() % 6); //Generate number number between 7% and 12%;
            int height = 30 + (rand() % 41); //Range between 30% and 70%

            float buildingWidth = width * step; //Values for the width of the building
            float buildingHeight = (2.0 * (height / 100.0)) - 1.0;

            //If to wide, we just fill the remaining.
            if((progress + buildingWidth) >= 1.0f) {
                buildingWidth = 1.0f - progress;
            }

            float color = 0.7 - (1.6 * (width / 50.0));

            //Calculating texture coordinates based on width and height
            float tWidth = 1.0;
            float tHeight = 0.0;

            for(int i = 0; i < (height / 15); i++) tHeight++;

            //Adding the vertices
            for (int i = 0; i < 6; i++) {
                float nx = 0.0f, ny = 0.0f, nz = 0.0f; //normals
                float z1 = -0.2f, z2 = 0.2f; //z value

                //Based on which size we are working on - updating values to fit
                switch (i) {
                case 0: //front
                    nz = 1.0;
                    z1 = 0.2;
                    z2 = 0.2;
                    break;
                case 1: //back
                    nz = -1.0;
                    z1 = -0.2;
                    z2 = -0.2;
                    break;
                case 2: //left
                    nx = -1.0;
                    z1 = -0.2;
                    z2 = 0.2;
                    break;
                case 3: //right
                    nx = 1.0;
                    z1 = -0.2;
                    z2 = 0.2;
                    break;
                case 4: // top
                    ny = 1.0;
                    z1 = -0.2;
                    z2 = 0.2;
                    break;
                case 5: //bottom
                    ny = -1.0;
                    z1 = -0.2;
                    z2 = 0.2;
                    break;
                }

                //For front, back, left and right
                if (i < 4) {
                    //bottom left
                    //Position xyz
                    skyline.push_back((i == 2) ? progress : progress + (i == 3 ? buildingWidth : 0.0f));
                    skyline.push_back(-1.0f);
                    skyline.push_back(z1);
                    //Color
                    skyline.push_back(color);
                    //Texture coords
                    skyline.push_back(0.0f);
                    skyline.push_back(0.0f);
                    //Normals
                    skyline.push_back(nx);
                    skyline.push_back(ny);
                    skyline.push_back(nz);

                    //Bottom right
                    skyline.push_back((i == 2) ? progress : progress + (i == 3 ? buildingWidth : buildingWidth));
                    skyline.push_back(-1.0f);
                    skyline.push_back(z2);  

                    skyline.push_back(color);

                    skyline.push_back(tWidth);
                    skyline.push_back(0.0f);

                    skyline.push_back(nx);
                    skyline.push_back(ny);
                    skyline.push_back(nz);

                    // Top left
                    skyline.push_back((i == 2) ? progress : progress + (i == 3 ? buildingWidth : 0.0f));
                    skyline.push_back(buildingHeight);
                    skyline.push_back(z1);

                    skyline.push_back(color); 

                    skyline.push_back(0.0f);
                    skyline.push_back(tHeight);

                    skyline.push_back(nx);
                    skyline.push_back(ny);
                    skyline.push_back(nz);

                    // Top right
                    skyline.push_back((i == 2) ? progress : progress + (i == 3 ? buildingWidth : buildingWidth));
                    skyline.push_back(buildingHeight);
                    skyline.push_back(z2);     

                    skyline.push_back(color);

                    skyline.push_back(tWidth); 
                    skyline.push_back(tHeight);

                    skyline.push_back(nx); 
                    skyline.push_back(ny); 
                    skyline.push_back(nz);  
                } else { //Top and bottom
                    //Front left
                    skyline.push_back(progress);
                    skyline.push_back((i == 4) ? buildingHeight : -1.0f);
                    skyline.push_back(z1);

                    skyline.push_back(color);

                    skyline.push_back(0.0f);
                    skyline.push_back(0.0f);

                    skyline.push_back(nx); 
                    skyline.push_back(ny); 
                    skyline.push_back(nz); 

                    //Front right
                    skyline.push_back(progress + buildingWidth);
                    skyline.push_back((i == 4) ? buildingHeight : -1.0f);
                    skyline.push_back(z1);

                    skyline.push_back(color);

                    skyline.push_back(0.0f);
                    skyline.push_back(0.0f);

                    skyline.push_back(nx);
                    skyline.push_back(ny);
                    skyline.push_back(nz); 

                    //back left
                    skyline.push_back(progress);
                    skyline.push_back((i == 4) ? buildingHeight : -1.0f); 
                    skyline.push_back(z2);

                    skyline.push_back(color);

                    skyline.push_back(0.0f);
                    skyline.push_back(0.0f);

                    skyline.push_back(nx);
                    skyline.push_back(ny);
                    skyline.push_back(nz);

                    //Back right
                    skyline.push_back(progress + buildingWidth);
                    skyline.push_back((i == 4) ? buildingHeight : -1.0f);
                    skyline.push_back(z2);

                    skyline.push_back(color);

                    skyline.push_back(0.0f);
                    skyline.push_back(0.0f);

                    skyline.push_back(nx); 
                    skyline.push_back(ny);
                    skyline.push_back(nz);
                }
            }       


            //Storing posible possition on top of the building
            gorillaPos.push_back(std::make_pair(progress + (buildingWidth / 2), buildingHeight));

            progress += buildingWidth;
        }

        return std::make_pair(skyline, gorillaPos);
    }


    std::vector<unsigned int> GenerateSkylineTopology(int buildingCount) {
        std::vector<unsigned int> topology;

        for(unsigned int i = 0; i < buildingCount; i++) {
            unsigned int offset = i * 24; //24 = vertices per rectangle

            //front
            topology.push_back(offset);
            topology.push_back(offset + 1);
            topology.push_back(offset + 2);

            topology.push_back(offset + 1);
            topology.push_back(offset + 2);
            topology.push_back(offset + 3); 

            //back
            topology.push_back(offset + 4);
            topology.push_back(offset + 5);
            topology.push_back(offset + 6);

            topology.push_back(offset + 5);
            topology.push_back(offset + 6);
            topology.push_back(offset + 7); 

            //left
            topology.push_back(offset + 8); 
            topology.push_back(offset + 10);
            topology.push_back(offset + 9);

            topology.push_back(offset + 9);
            topology.push_back(offset + 10);
            topology.push_back(offset + 11); 

            //right
            topology.push_back(offset + 12);
            topology.push_back(offset + 14);
            topology.push_back(offset + 13);

            topology.push_back(offset + 13);
            topology.push_back(offset + 14);
            topology.push_back(offset + 15);

            //top
            topology.push_back(offset + 16);
            topology.push_back(offset + 18);
            topology.push_back(offset + 17);

            topology.push_back(offset + 17);
            topology.push_back(offset + 18);
            topology.push_back(offset + 19);

            //bottom
            topology.push_back(offset + 20);
            topology.push_back(offset + 21);
            topology.push_back(offset + 22);

            topology.push_back(offset + 21); 
            topology.push_back(offset + 22);
            topology.push_back(offset + 23); 
        }

        return topology;
    }

// Cube vertex data (positions)
    constexpr std::array<float, 5 * 8> UnitCubeVertices = {
    // Positions        // Texture Coordinates
    -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, // 0
     0.5f, -0.5f, -0.5f, 1.0f, 0.0f, // 1
     0.5f,  0.5f, -0.5f, 1.0f, 1.0f, // 2
    -0.5f,  0.5f, -0.5f, 0.0f, 1.0f, // 3
    -0.5f, -0.5f,  0.5f, 0.0f, 0.0f, // 4
     0.5f, -0.5f,  0.5f, 1.0f, 0.0f, // 5
     0.5f,  0.5f,  0.5f, 1.0f, 1.0f, // 6
    -0.5f,  0.5f,  0.5f, 0.0f, 1.0f  // 7
};

    // Cube topology (indices)
    constexpr std::array<unsigned int, 6 * 2 * 3> UnitCubeIndices = {
        // Front face
        0, 1, 2, 2, 3, 0,
        // Back face
        4, 5, 6, 6, 7, 4,
        // Left face
        0, 4, 7, 7, 3, 0,
        // Right face
        1, 5, 6, 6, 2, 1,
        // Top face
        3, 2, 6, 6, 7, 3,
        // Bottom face
        0, 1, 5, 5, 4, 0
    };

    constexpr std::array<float, 3 * 24 * 2> UnitCube3D24WNormals = {
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  
         0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f, 

        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 
         0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 

        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f, 
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,

         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  
         0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f, 
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  

        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  
        -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f, 
         0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,

        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  
         0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f
    };

    // Topology (indices for the 12 triangles)
    constexpr std::array<unsigned int, 6 * 3 * 2> UnitCube3DTopologyTriangles24 = {
        0, 1, 2,  2, 3, 0,
        4, 5, 6,  6, 7, 4,
        8, 9, 10, 10, 11, 8,
        12, 13, 14, 14, 15, 12,
        16, 17, 18, 18, 19, 16,
        20, 21, 22, 22, 23, 20
    };

    std::vector<float> GenerateSphereCoordinates(int rings, int sectors) {
        std::vector<float> coords;
        float R = 1.0f / (float)(rings - 1);
        float S = 1.0f / (float)(sectors - 1);

        for (unsigned int r = 0; r < rings; ++r) {
            for (unsigned int s = 0; s < sectors; ++s) {
                float theta = 2.0f * M_PI * s * S;
                float phi = M_PI * r * R;

                float x = sinf(phi) * cosf(theta);
                float y = cosf(phi);
                float z = sinf(phi) * sinf(theta);

                coords.push_back(x);
                coords.push_back(y);
                coords.push_back(z);
            }
        }

        return coords;
    }

    std::vector<unsigned int> GenerateShpereTopology(int rings, int sectors) {
        std::vector<unsigned int> indices;

        for (unsigned int r = 0; r < rings - 1; ++r) {
            for (unsigned int s = 0; s < sectors - 1; ++s) {
                unsigned int curRow = r * sectors;
                unsigned int nextRow = (r + 1) * sectors;

                indices.push_back(curRow + s);
                indices.push_back(nextRow + s);
                indices.push_back(nextRow + (s + 1));

                indices.push_back(curRow + s);
                indices.push_back(nextRow + (s + 1));
                indices.push_back(curRow + (s + 1));
            }
        }

        return indices;
    }    
}

#endif // GEOMETRICTOOLS_H
