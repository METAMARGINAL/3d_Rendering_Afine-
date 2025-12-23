#pragma once

#include <glm/glm.hpp>

struct VertexData
{
    glm::vec3 position;  // координаты (x, y, z)
    glm::vec2 uv;        // текстурные координаты (u, v)
    glm::vec3 normal;    // нормаль (nx, ny, nz)
};
