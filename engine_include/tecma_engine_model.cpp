#include "tecma_engine_model.hpp"

namespace TecmaEngine   {
    TecmaModel::TecmaModel(
        const VkDevice &Device, 
        const VkPhysicalDevice &PhysicalDevice, 
        const VkPhysicalDeviceMemoryProperties &MemoryProperties, 
        const std::vector<uint32_t> &UsedFamilyIndices,
        const std::string &ModelPath        
    )    {
        LoadModel(
            Device,
            PhysicalDevice,
            MemoryProperties,
            UsedFamilyIndices,
            ModelPath
        );

    }

    const std::vector<TecmaVertex> &TecmaModel::GetVertices() const { return Vertices; }
    const std::vector<uint16_t> &TecmaModel::GetIndices() const { return Indices; }

    void TecmaModel::CleanModelClass(
        const VkDevice &Device
    )   {
        VertexBuffer.CleanBufferClass(
            Device
        );

        IndexBuffer.CleanBufferClass(
            Device
        );

    }

    void TecmaModel::BindModelVertices(
        const VkCommandBuffer &Commandbuffer
    )    {
        VkDeviceSize offsets[] = {0};

        vkCmdBindVertexBuffers(
            Commandbuffer,
            0,
            1,
            &VertexBuffer.GetBuffer(),
            offsets
        );

    }

    void TecmaModel::BindModelIndices(
        const VkCommandBuffer &Commandbuffer
    ) {
        VkDeviceSize offsets[] = {0};

        vkCmdBindIndexBuffer(
            Commandbuffer,
            IndexBuffer.GetBuffer(),
            0,
            VK_INDEX_TYPE_UINT16
        );

    }

    void TecmaModel::HelloTriangle(
        const VkDevice &Device, 
        const VkPhysicalDevice &PhysicalDevice, 
        const VkPhysicalDeviceMemoryProperties &MemoryProperties, 
        const std::vector<uint32_t> &UsedFamilyIndices    
    )    {
        Vertices = {
            TecmaVertex{
                {0.5f, 0.5f, 0.0f},
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f}
            },
            TecmaVertex{ 
                {0.5f, 0.0f, 0.0f},
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f}
            },
            TecmaVertex{
                {0.0f, 0.5f, 0.0f},
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f}
            }
        };

        Indices = {
            0, 1, 2
        };

        VertexBuffer.CreateBuffer(
            Device,
            PhysicalDevice,
            MemoryProperties,
            VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
            UsedFamilyIndices,
            sizeof(Vertices[0]) * Vertices.size(),
            Vertices.data()
        );

        IndexBuffer.CreateBuffer(
            Device,
            PhysicalDevice,
            MemoryProperties,
            VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
            UsedFamilyIndices,
            sizeof(Indices[0]) * Indices.size(),
            Indices.data()
        );

    }

    void TecmaModel::HelloCube(
        const VkDevice &Device, 
        const VkPhysicalDevice &PhysicalDevice, 
        const VkPhysicalDeviceMemoryProperties &MemoryProperties, 
        const std::vector<uint32_t> &UsedFamilyIndices    
    )   {
        Vertices = {
            TecmaVertex{
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f}    
            },
            TecmaVertex{
                {1.0f, 0.0f, 0.0f},
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f}    
            },
            TecmaVertex{
                {0.0f, 0.0f, 1.0f},
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f}    
            },
            TecmaVertex{
                {1.0f, 0.0f, 1.0f},
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f}    
            },
            TecmaVertex{
                {0.0f, 1.0f, 0.0f},
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f}    
            },
            TecmaVertex{
                {1.0f, 1.0f, 0.0f},
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f}    
            },
            TecmaVertex{
                {0.0f, 1.0f, 1.0f},
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f}    
            },
            TecmaVertex{
                {1.0f, 1.0f, 1.0f},
                {0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f}    
            }
            
        };            
            
        // 000 100 110 0, 1, 5,
        // 110 010 000 5, 4, 0,
        // 001 101 111 2, 3, 7,
        // 111 011 001 7, 6, 2,
        // 000 001 011 0, 2, 6,
        // 011 010 000 6, 4, 0,
        // 100 101 111 1, 3, 7,
        // 111 110 100 7, 5, 1,
        // 000 100 101 0, 1, 3,
        // 101 001 000 3, 2, 9,
        // 010 110 111 4, 5, 7,
        // 111 011 010 7. 6, 4
        
        Indices = {
            0, 1, 5,
            5, 4, 0,
            2, 3, 7,
            7, 6, 2,
            0, 2, 6,
            6, 4, 0,
            1, 3, 7,
            7, 5, 1,
            0, 1, 3,
            3, 2, 9,
            4, 5, 7,
            7, 6, 4
        };

        VertexBuffer.CreateBuffer(
            Device,
            PhysicalDevice,
            MemoryProperties,
            VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
            UsedFamilyIndices,
            sizeof(Vertices[0]) * Vertices.size(),
            Vertices.data()
        );

        IndexBuffer.CreateBuffer(
            Device,
            PhysicalDevice,
            MemoryProperties,
            VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
            UsedFamilyIndices,
            sizeof(Indices[0]) * Indices.size(),
            Indices.data()
        );

    }

    void TecmaModel::LoadModel(
        const VkDevice &Device, 
        const VkPhysicalDevice &PhysicalDevice, 
        const VkPhysicalDeviceMemoryProperties &MemoryProperties, 
        const std::vector<uint32_t> &UsedFamilyIndices,        
        const std::string &ModelFilePath
    )   {
        FILE* File;
        File = fopen(ModelFilePath.c_str(), "r");

        if(!File)
            throw std::runtime_error("Failed to load model!");

        char Buffer[256];
        uint32_t Line = 0;
        int PositionCount = 0;
        int UvCount = 0;
        int NormalCount = 0;

        while(
            fgets(Buffer, sizeof(Buffer), File)
        )   {
            char* Token = strtok(Buffer, " ");

            if (
                strcmp(Token, "v") 
                ==
                0
            ) {
                Token = strtok(NULL, " ");
                char* Refs[4]; 
                int Count = 0;

                while (Token != NULL && Count < 64) {
                    Refs[Count++] = strdup(Token); 
                    Token = strtok(NULL, " ");
                }

                float X = atof(Refs[0]);
                float Y = atof(Refs[1]);
                float Z = atof(Refs[2]);

                Vertices.emplace_back(
                    TecmaVertex{
                        {X, Y, Z},
                        {0.0f, 0.0f, 0.0f},
                        {0.0f, 0.0f}
                    }
                );

                PositionCount++;

                for(int i = 0; i < Count; i++)
                    free(Refs[i]);

            }
            else if(
                strcmp(Token, "vt") 
                ==
                0
            )  {
                Token = strtok(NULL, " ");
                char* Refs[2]; 
                int Count = 0;

                while (Token != NULL && Count < 64) {
                    Refs[Count++] = strdup(Token); 
                    Token = strtok(NULL, " ");
                }

                float X = atof(Refs[0]);
                float Y = atof(Refs[1]);

                Vertices[UvCount].TecmaVertexTextureUv = {
                    X, 
                    Y
                };

                UvCount++;

                for(int i = 0; i < Count; i++)
                    free(Refs[i]);

            }
            else if(
                strcmp(Token, "vn") 
                ==
                0
            )  {
                Token = strtok(NULL, " ");
                char* Refs[3]; 
                int Count = 0;

                while (Token != NULL && Count < 64) {
                    Refs[Count++] = strdup(Token); 
                    Token = strtok(NULL, " ");
                }

                float X = atof(Refs[0]);
                float Y = atof(Refs[1]);
                float Z = atof(Refs[2]);

                Vertices[NormalCount].TecmaVertexNormal = {
                    X,
                    Y,
                    Z
                };

                NormalCount++;

                for(int i = 0; i < Count; i++)
                    free(Refs[i]);

            }
            else if(
                strcmp(Token, "f") 
                ==
                0
            ) { 
                Token = strtok(NULL, " ");
                char* Refs[64]; 
                int Count = 0;
                int VIndex = 0;
                int TIndex = 0;
                int NIndex = 0;

                std::vector<int> FaceIndices;

                while (Token != NULL && Count < 64) {
                    Refs[Count] = strdup(Token); 
                    Token = strtok(NULL, " ");
                    
                    if(
                        sscanf(Refs[Count], "%d/%d/%d", &VIndex, &TIndex, &NIndex) == 3
                    ) {
                        FaceIndices.emplace_back(VIndex - 1);
                    } 
                    else if(
                        sscanf(Refs[Count], "%d//%d", &VIndex, &NIndex) == 2
                    ) {
                        FaceIndices.emplace_back(VIndex - 1);
                    } 
                    else if(
                        sscanf(Refs[Count], "%d/%d", &VIndex, &TIndex) == 2
                    ) {
                        FaceIndices.emplace_back(VIndex - 1);
                    }else if(
                        sscanf(Refs[Count], "%d", &VIndex) == 1
                    ) {
                        FaceIndices.emplace_back(VIndex - 1);
                    }

                    Count++;

                }

                if(FaceIndices.size() > 3)  {
                    TriangulateShape(
                        FaceIndices,
                        Count
                    );

                }
                else if(FaceIndices.size() == 3)    {
                    for(auto &Index : FaceIndices)
                        Indices.emplace_back(Index);

                }
                else
                    throw std::runtime_error("This model face is line or single point in space!");

            }

            Line++;
            
        }

        std::cout << "Vertices: " << Vertices.size() << " Indices: " << Indices.size() << std::endl;

        VertexBuffer.CreateBuffer(
            Device,
            PhysicalDevice,
            MemoryProperties,
            VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
            UsedFamilyIndices,
            sizeof(Vertices[0]) * Vertices.size(),
            Vertices.data()
        );

        IndexBuffer.CreateBuffer(
            Device,
            PhysicalDevice,
            MemoryProperties,
            VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
            UsedFamilyIndices,
            sizeof(Indices[0]) * Indices.size(),
            Indices.data()
        );

    }

    void TecmaModel::TriangulateShape(
        std::vector<int> &Face,
        const int &Count
    )   {
        glm::vec3 FaceNormal = glm::normalize(
            glm::cross(
                Vertices[Face[0]].TecmaVertexPosition - Vertices[Face[1]].TecmaVertexPosition,
                Vertices[Face[1]].TecmaVertexPosition - Vertices[Face[2]].TecmaVertexPosition
            )
        );

        glm::vec3 FirstEdgeDirection = glm::normalize(
            Vertices[Face[0]].TecmaVertexPosition - Vertices[Face[1]].TecmaVertexPosition
        );

        glm::vec3 PerpendicularInPlane = glm::cross(
            FaceNormal, FirstEdgeDirection
        );

        std::vector<glm::vec2> PointsFrom3DTo2D;

        for(int i = 0; i < Face.size(); i++)    {
            glm::vec3 Relative = Vertices[Face[i]].TecmaVertexPosition - Vertices[Face[0]].TecmaVertexPosition;
            float X2D = glm::dot(
                Relative,
                FirstEdgeDirection
            );
            float Y2D = glm::dot(
                Relative,
                PerpendicularInPlane
            );

            PointsFrom3DTo2D.emplace_back(
                glm::vec2{
                    X2D,
                    Y2D
                }

            );

        }

        int Index = 0;

        while(Face.size() > 3)  {
            for(int i = 1; i < PointsFrom3DTo2D.size(); i++)    {
                if(
                    Index == i - 1  ||
                    Index == i      ||
                    Index == i + 1
                ) break;
                
                if(
                    Convexity2D(
                        PointsFrom3DTo2D[Index] - PointsFrom3DTo2D[Index - 1],
                        PointsFrom3DTo2D[Index + 1] - PointsFrom3DTo2D[Index]
                    ) > 0 &&
                    !IsPoint2DInTriangle2D(
                        PointsFrom3DTo2D[Index],
                        std::tuple<glm::vec2, glm::vec2, glm::vec2>(
                            PointsFrom3DTo2D[i - 1],
                            PointsFrom3DTo2D[i],
                            PointsFrom3DTo2D[i + 1]
                        )
                    )
                )   {
                    Indices.push_back(Face[i - 1]);
                    Indices.push_back(Face[i]);
                    Indices.push_back(Face[i + 1]);

                    Face.erase(Face.begin() + i);
                    PointsFrom3DTo2D.erase(PointsFrom3DTo2D.begin() + i);

                    break;

                }

            }

            Index++;

        }

    }

};