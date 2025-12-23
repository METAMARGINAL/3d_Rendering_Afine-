#include "GLShader.h"
#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>

GLShader::GLShader(unsigned int programId)
    : m_shaderId(programId)
{
}

GLShader::~GLShader()
{
    if (m_shaderId != 0)
        glDeleteProgram(m_shaderId);
}

void GLShader::bind() const
{
    glUseProgram(m_shaderId);
}

void GLShader::release() const
{
    glUseProgram(0);
}

void GLShader::setInt(const std::string& name, int value)
{
    glUniform1i(glGetUniformLocation(m_shaderId, name.c_str()), value);
}

void GLShader::setIntArray(const std::string& name, int* values, uint32_t count)
{
    glUniform1iv(glGetUniformLocation(m_shaderId, name.c_str()), count, values);
}

void GLShader::setFloat(const std::string& name, float value)
{
    glUniform1f(glGetUniformLocation(m_shaderId, name.c_str()), value);
}

void GLShader::setVec2(const std::string& name, const glm::vec2& value)
{
    glUniform2fv(glGetUniformLocation(m_shaderId, name.c_str()), 1, glm::value_ptr(value));
}

void GLShader::setVec3(const std::string& name, const glm::vec3& value)
{
    glUniform3fv(glGetUniformLocation(m_shaderId, name.c_str()), 1, glm::value_ptr(value));
}

void GLShader::setVec4(const std::string& name, const glm::vec4& value)
{
    glUniform4fv(glGetUniformLocation(m_shaderId, name.c_str()), 1, glm::value_ptr(value));
}

void GLShader::setMat3(const std::string& name, const glm::mat3& matrix)
{
    glUniformMatrix3fv(glGetUniformLocation(m_shaderId, name.c_str()), 1, GL_FALSE, glm::value_ptr(matrix));
}

void GLShader::setMat4(const std::string& name, const glm::mat4& matrix)
{
    glUniformMatrix4fv(glGetUniformLocation(m_shaderId, name.c_str()), 1, GL_FALSE, glm::value_ptr(matrix));
}

int GLShader::attributeLocation(const std::string& attributeName)
{
    return glGetAttribLocation(m_shaderId, attributeName.c_str());
}

void GLShader::enableAttributeArray(const int attributeLocation)
{
    glEnableVertexAttribArray(attributeLocation);
}

void GLShader::disableAttributeArray(const int attributeLocation)
{
    glDisableVertexAttribArray(attributeLocation);
}

void GLShader::setAttributeBuffer(const int attributeLocation, const int size, const unsigned int& type,
    int stride, const void* pointer)
{
    glVertexAttribPointer(attributeLocation, size, type, GL_FALSE, stride, pointer);
}
