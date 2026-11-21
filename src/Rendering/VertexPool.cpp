#include "../../include/GraphicsStructures/VertexPool.h"

class SubmitDriver {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C(int handle);
};

namespace Graphics {
void* GetSubmitDriver();
}

// From src/Rendering/0x00562250_GraphicsStructures_VertexPool_VertexPool.cpp
// FUNCTION: 0x00562250
GraphicsStructures::VertexPool::VertexPool()
    : mutex(true, 0)
{
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
    unk30 = 0;
}

// From src/Rendering/0x00562280_GraphicsStructures_VertexPool_VertexPool.cpp
// FUNCTION: 0x00562280
GraphicsStructures::VertexPool::~VertexPool()
{
    SubmitDriver* d = (SubmitDriver*)Graphics::GetSubmitDriver();
    if (unk24 != 0)
        d->vf5C(unk24);
    if (unk28 != 0)
        d->vf5C(unk28);
    unk24 = 0;
    unk28 = 0;
}
