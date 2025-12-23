#pragma once
#include "Buffer.h"

//хранить и использовать индексы треугольников (позволяет не дублировать вершины и экономит память).
class GLIndexBuffer : public Buffer
{
public:
    virtual ~GLIndexBuffer();

    bool isCreated() override;

    void destroy() override;

    void create() override;

    void bind() override;//привязывает EBO к текущему VAO, чтобы glDrawElements знал, какие индексы использовать.
    void release() override;

    void allocate(void* data, uint32_t size) override;

private:
    unsigned int m_indexBufferId = 0;

    bool m_isCreated = false;
    bool m_isAlreadyDestroyed = false;
};
