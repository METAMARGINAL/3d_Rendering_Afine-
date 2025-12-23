#pragma once
#include "VertexData.h"
#include <vector>
#include <glm/glm.hpp>

namespace Models
{
    inline void MakeQuad(std::vector<VertexData>& vertices, std::vector<unsigned int>& indices)
    {
        vertices = {
            { { -0.5f, 0.0f, -0.5f }, { 0.0f, 0.0f }, { 0.f, 1.f, 0.f } },
            { {  0.5f, 0.0f, -0.5f }, { 1.0f, 0.0f }, { 0.f, 1.f, 0.f } },
            { {  0.5f, 0.0f,  0.5f }, { 1.0f, 1.0f }, { 0.f, 1.f, 0.f } },
            { { -0.5f, 0.0f,  0.5f }, { 0.0f, 1.0f }, { 0.f, 1.f, 0.f } },
        };
        indices = { 0, 1, 2, 2, 3, 0 };
    }

    inline void MakeCube(std::vector<VertexData>& vertices, std::vector<unsigned int>& indices)
    {
        vertices = {
            // Front
            { { -0.5f, -0.5f,  0.5f }, { 0.f, 0.f }, { 0.f, 0.f, 1.f } },
            { {  0.5f, -0.5f,  0.5f }, { 1.f, 0.f }, { 0.f, 0.f, 1.f } },
            { {  0.5f,  0.5f,  0.5f }, { 1.f, 1.f }, { 0.f, 0.f, 1.f } },
            { { -0.5f,  0.5f,  0.5f }, { 0.f, 1.f }, { 0.f, 0.f, 1.f } },
            // Back
            { {  0.5f, -0.5f, -0.5f }, { 0.f, 0.f }, { 0.f, 0.f,-1.f } },
            { { -0.5f, -0.5f, -0.5f }, { 1.f, 0.f }, { 0.f, 0.f,-1.f } },
            { { -0.5f,  0.5f, -0.5f }, { 1.f, 1.f }, { 0.f, 0.f,-1.f } },
            { {  0.5f,  0.5f, -0.5f }, { 0.f, 1.f }, { 0.f, 0.f,-1.f } },
            // Top
            { { -0.5f,  0.5f,  0.5f }, { 0.f, 0.f }, { 0.f, 1.f, 0.f } },
            { {  0.5f,  0.5f,  0.5f }, { 1.f, 0.f }, { 0.f, 1.f, 0.f } },
            { {  0.5f,  0.5f, -0.5f }, { 1.f, 1.f }, { 0.f, 1.f, 0.f } },
            { { -0.5f,  0.5f, -0.5f }, { 0.f, 1.f }, { 0.f, 1.f, 0.f } },
            // Bottom
            { { -0.5f, -0.5f, -0.5f }, { 0.f, 0.f }, { 0.f,-1.f, 0.f } },
            { {  0.5f, -0.5f, -0.5f }, { 1.f, 0.f }, { 0.f,-1.f, 0.f } },
            { {  0.5f, -0.5f,  0.5f }, { 1.f, 1.f }, { 0.f,-1.f, 0.f } },
            { { -0.5f, -0.5f,  0.5f }, { 0.f, 1.f }, { 0.f,-1.f, 0.f } },
            // Right
            { {  0.5f, -0.5f,  0.5f }, { 0.f, 0.f }, { 1.f, 0.f, 0.f } },
            { {  0.5f, -0.5f, -0.5f }, { 1.f, 0.f }, { 1.f, 0.f, 0.f } },
            { {  0.5f,  0.5f, -0.5f }, { 1.f, 1.f }, { 1.f, 0.f, 0.f } },
            { {  0.5f,  0.5f,  0.5f }, { 0.f, 1.f }, { 1.f, 0.f, 0.f } },
            // Left
            { { -0.5f, -0.5f, -0.5f }, { 0.f, 0.f }, {-1.f, 0.f, 0.f } },
            { { -0.5f, -0.5f,  0.5f }, { 1.f, 0.f }, {-1.f, 0.f, 0.f } },
            { { -0.5f,  0.5f,  0.5f }, { 1.f, 1.f }, {-1.f, 0.f, 0.f } },
            { { -0.5f,  0.5f, -0.5f }, { 0.f, 1.f }, {-1.f, 0.f, 0.f } },
        };

        indices = {
             0,  1,  2,  2,  3,  0,
             4,  5,  6,  6,  7,  4,
             8,  9, 10, 10, 11,  8,
            12, 13, 14, 14, 15, 12,
            16, 17, 18, 18, 19, 16,
            20, 21, 22, 22, 23, 20
        };
    }

    inline void MakePyramid(std::vector<VertexData>& vertices, std::vector<unsigned int>& indices)
    {
        float h = 1.0f;
        float b = 0.5f;

        // Нормали для боковых граней
        glm::vec3 n_front = glm::normalize(glm::vec3(0.0f, h, b));
        glm::vec3 n_right = glm::normalize(glm::vec3(b, h, 0.0f));
        glm::vec3 n_back = glm::normalize(glm::vec3(0.0f, h, -b));
        glm::vec3 n_left = glm::normalize(glm::vec3(-b, h, 0.0f));

        vertices = {
            // Основание
            { { -b, 0.f, -b }, { 0.f, 0.f }, { 0.f,-1.f, 0.f } }, // 0
            { {  b, 0.f, -b }, { 1.f, 0.f }, { 0.f,-1.f, 0.f } }, // 1
            { {  b, 0.f,  b }, { 1.f, 1.f }, { 0.f,-1.f, 0.f } }, // 2
            { { -b, 0.f,  b }, { 0.f, 1.f }, { 0.f,-1.f, 0.f } }, // 3

            // Вершина для каждой грани с собственной нормалью
            { { 0.f, h, 0.f }, { 0.5f, 0.5f }, n_front }, // 4
            { { 0.f, h, 0.f }, { 0.5f, 0.5f }, n_right }, // 5
            { { 0.f, h, 0.f }, { 0.5f, 0.5f }, n_back  }, // 6
            { { 0.f, h, 0.f }, { 0.5f, 0.5f }, n_left  }, // 7
        };

        indices = {
            // Основание
            0, 2, 1,
            0, 3, 2,
            // Боковые грани
            0, 1, 4,  // front
            1, 2, 5,  // right
            2, 3, 6,  // back
            3, 0, 7   // left
        };
    }
}
