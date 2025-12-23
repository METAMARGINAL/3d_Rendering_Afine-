#include "GLVertexBuffer.h"
#include <glad/glad.h>

GLVertexBuffer::~GLVertexBuffer()
{
    if (m_isCreated && !m_isAlreadyDestroyed)
        destroy();
}

bool GLVertexBuffer::isCreated()
{
    return m_isCreated;
}

void GLVertexBuffer::create()
{
    if (m_isCreated)
        return;

    glGenVertexArrays(1, &m_VAO);
    glGenBuffers(1, &m_VBO);

    m_isCreated = true;
    m_isAlreadyDestroyed = false;
}

void GLVertexBuffer::bind()
{
    glBindVertexArray(m_VAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
}

void GLVertexBuffer::release()
{
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void GLVertexBuffer::allocate(void* data, uint32_t size)
{
    bind();
    glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);
}

void GLVertexBuffer::destroy()
{
    if (!m_isCreated || m_isAlreadyDestroyed)
        return;

    glDeleteBuffers(1, &m_VBO);
    glDeleteVertexArrays(1, &m_VAO);

    m_isAlreadyDestroyed = true;
    m_isCreated = false;
}
