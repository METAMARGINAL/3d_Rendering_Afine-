#include "GLModel.h"
#include <glad/glad.h>



GLModel::GLModel(const std::vector<VertexData>& vertices,
    const std::vector<unsigned int>& indices,
    GLShader* shader)
    : m_vertices(vertices)
    , m_indices(indices)
    , m_modelShaderProgram(shader) // »нициализируем правильно
{
    initialize();
}

GLModel::~GLModel()
{
    m_vertexBuffer.destroy();
    m_indexBuffer.destroy();
    // shader не удал€ем - управл€етс€ в main
}

void GLModel::initialize()
{
    m_vertexBuffer.create();
    m_vertexBuffer.bind();
    m_vertexBuffer.allocate(m_vertices.data(), static_cast<uint32_t>(m_vertices.size() * sizeof(VertexData)));
    m_vertexBuffer.release();

    m_indexBuffer.create();
    m_indexBuffer.bind();
    m_indexBuffer.allocate(m_indices.data(), static_cast<uint32_t>(m_indices.size() * sizeof(unsigned int)));
    m_indexBuffer.release();
}

void GLModel::draw(const glm::mat4& view, const glm::mat4& projection)
{
    m_modelShaderProgram->bind();

    glm::mat4 model = m_transform.getModelMatrix();
    m_modelShaderProgram->setMat4("u_Model", model);
    m_modelShaderProgram->setMat4("u_View", view);
    m_modelShaderProgram->setMat4("u_Projection", projection);

    m_modelShaderProgram->setVec3("u_ObjectColor", m_color);
    m_modelShaderProgram->setVec3("u_LightColor", glm::vec3(1.f));
    m_modelShaderProgram->setVec3("u_LightPos", glm::vec3(2.f, 2.f, 2.f));

    m_vertexBuffer.bind();

    m_modelShaderProgram->enableAttributeArray(0);
    m_modelShaderProgram->setAttributeBuffer(0, 3, GL_FLOAT, sizeof(VertexData),
        (void*)offsetof(VertexData, position));

    m_modelShaderProgram->enableAttributeArray(1);
    m_modelShaderProgram->setAttributeBuffer(1, 2, GL_FLOAT, sizeof(VertexData),
        (void*)offsetof(VertexData, uv));

    m_modelShaderProgram->enableAttributeArray(2);
    m_modelShaderProgram->setAttributeBuffer(2, 3, GL_FLOAT, sizeof(VertexData),
        (void*)offsetof(VertexData, normal));

    m_indexBuffer.bind();
    glDrawElements(GL_TRIANGLES, static_cast<int>(m_indices.size()), GL_UNSIGNED_INT, nullptr);
    m_indexBuffer.release();

    m_modelShaderProgram->disableAttributeArray(0);
    m_modelShaderProgram->disableAttributeArray(1);
    m_modelShaderProgram->disableAttributeArray(2);

    m_vertexBuffer.release();
    m_modelShaderProgram->release();
}
