#pragma once
#include "Buffer.h"
//Нужен, чтобы вместо «ручных» glGenBuffer/glBindBuffer/glBufferData использовать один аккуратный класс.
class GLVertexBuffer : public Buffer
{
public:
    virtual ~GLVertexBuffer();

    bool isCreated() override;

    void destroy() override;

    void create() override;//создаёт VAO и VBO (glGenVertexArrays, glGenBuffers).

    void bind() override;//привязывает VAO и VBO, готовя их к настройке атрибутов и отрисовке.
    void release() override;//отвязывает VAO и VBO, готовя их к настройке атрибутов и отрисовке.

    void allocate(void* data, uint32_t size) override;//загружает массив вершин в GPU 

private:
    unsigned int m_VAO = 0;
    unsigned int m_VBO = 0;

    bool m_isCreated = false;
    bool m_isAlreadyDestroyed = false;
};
