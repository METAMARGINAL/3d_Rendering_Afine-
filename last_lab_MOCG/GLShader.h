#pragma once
#include "Shader.h"
#include <glm/glm.hpp>
//Конкретная реализация Shader для OpenGL, работает с ID программы 
//Нужен как «обёртка над шейдерной программой»: всё взаимодействие с шейдером (матрицы, цвета, свет) идёт через методы этого класса.
class GLShader : public Shader
{
public:
    GLShader(unsigned int programId);
    virtual ~GLShader();

    void bind() const override;
    void release() const override;

    void setInt(const std::string& name, int value) override;
    void setIntArray(const std::string& name, int* values, uint32_t count) override;
    void setFloat(const std::string& name, float value) override;
    void setVec2(const std::string& name, const glm::vec2& value) override;
    void setVec3(const std::string& name, const glm::vec3& value) override;
    void setVec4(const std::string& name, const glm::vec4& value) override;
    void setMat3(const std::string& name, const glm::mat3& matrix) override;
    void setMat4(const std::string& name, const glm::mat4& matrix) override;

    int attributeLocation(const std::string& attributeName);
    void enableAttributeArray(const int attributeLocation);
    void disableAttributeArray(const int attributeLocation);
    void setAttributeBuffer(const int attributeLocation, const int size, const unsigned int& type,
        int stride, const void* pointer);

    unsigned int id() const { return m_shaderId; }

private:
    unsigned int m_shaderId = 0;
};
