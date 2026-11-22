#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
namespace Renderer {

class Obj {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void Unk4(void* visitor);
    virtual void Unk5(void* visitor);
};

class Stub {
public:
    int unk0;
    Obj* GetDword_0x0();
};

}

namespace GraphicsStructures {

class ObjectNodeMesh {
public:
    char pad0[0x179];
    unsigned char flag179;
    char pad1[0x1b8 - 0x17a];
    Renderer::Obj* ptr1b8;
    char pad2[0x1c0 - 0x1bc];
    Renderer::Stub stub1c0;
    void CollectResourceFootprint(void* visitor);
};

}

// FUNCTION: 0x0055A900
void GraphicsStructures::ObjectNodeMesh::CollectResourceFootprint(void* visitor)
{
    unsigned saved = *(unsigned*)((char*)visitor + 0x24);
    if (flag179 != 0) {
        *(unsigned*)((char*)visitor + 0x24) = saved | 1;
    }
    ((ObjectNode*)this)->ObjectNode::CollectResourceFootprint(visitor);
    if (stub1c0.unk0 != 0) {
        stub1c0.GetDword_0x0()->Unk4(visitor);
    }
    if (ptr1b8 != 0) {
        ptr1b8->Unk5(visitor);
    }
    *(unsigned*)((char*)visitor + 0x24) = saved;
}
