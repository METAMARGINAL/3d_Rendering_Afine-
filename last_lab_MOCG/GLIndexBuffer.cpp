#include "GLIndexBuffer.h"
#include <glad/glad.h>

GLIndexBuffer::~GLIndexBuffer()
{
    if (m_isCreated && !m_isAlreadyDestroyed)
        destroy();
}

bool GLIndexBuffer::isCreated()
{
    return m_isCreated;
}

void GLIndexBuffer::create()
{
    if (m_isCreated)
        return;

    glGenBuffers(1, &m_indexBufferId);

    m_isCreated = true;
    m_isAlreadyDestroyed = false;
}

void GLIndexBuffer::bind()
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_indexBufferId);
}

void GLIndexBuffer::release()
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void GLIndexBuffer::allocate(void* data, uint32_t size)
{
    bind();
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);
}

void GLIndexBuffer::destroy()
{
    if (!m_isCreated || m_isAlreadyDestroyed)
        return;

    glDeleteBuffers(1, &m_indexBufferId);

    m_isAlreadyDestroyed = true;
    m_isCreated = false;
}
