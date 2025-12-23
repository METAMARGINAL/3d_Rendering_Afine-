#pragma once
#include "VertexData.h"
#include "GLVertexBuffer.h"
#include "GLIndexBuffer.h"
#include "GLShader.h"
#include "AffineTransform3D.h"
#include <vector>

// Хранит геометрию (вершины + индексы)
//Управляет GPU - буферами(VBO / VAO / EBO)
//Знает свою трансформацию(позиция, поворот, масштаб)
//Умеет себя рисовать через draw()
//Использует шейдер для рендеринга

class GLModel
{
public:
    GLModel(const std::vector<VertexData>& vertices,
        const std::vector<unsigned int>& indices,
        GLShader* shader);
    ~GLModel();

    void draw(const glm::mat4& view, const glm::mat4& projection);

    AffineTransform3D& transform() { return m_transform; }
    const AffineTransform3D& transform() const { return m_transform; }

    void setColor(const glm::vec3& c) { m_color = c; }

private:
    void initialize();

    std::vector<VertexData>   m_vertices;
    std::vector<unsigned int> m_indices;

    GLVertexBuffer m_vertexBuffer;
    GLIndexBuffer  m_indexBuffer;
    GLShader* m_modelShaderProgram; 

    AffineTransform3D m_transform;
    glm::vec3         m_color = glm::vec3(1.f, 0.5f, 0.31f);
};
