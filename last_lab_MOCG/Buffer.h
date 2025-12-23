#pragma once
#include <cstdint>

class Buffer
{
public:
    virtual ~Buffer() = default;

    virtual bool isCreated() = 0;

    virtual void destroy() = 0;

    virtual void create() = 0;

    virtual void bind() = 0;//делает буфер активным в текущем контексте OpenGL, чтобы последующие команды работали именно с ним.
    virtual void release() = 0;//делает обратное Ч отв€зывает буфер, прив€зыва€ вместо него Ђнулевойї объект:

    virtual void allocate(void* data, uint32_t size) = 0;
};
