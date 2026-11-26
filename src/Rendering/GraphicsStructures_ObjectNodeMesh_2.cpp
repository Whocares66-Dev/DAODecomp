#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/ObjectNode.h"

namespace Graphics {

}

namespace GraphicsStructures {


class ObjectNodeMesh {
public:
    void Render(void* context);
};
}

namespace Graphics { class MaterialPass; }

// Supply the nonvirtual member defined at 0x004F4AC0 alongside the destructor.
namespace GraphicsStructures {
class ObjectNodeMeshSub {
public:
    void RenderPasses(void* context, int a, int b);
};
}

// From src/Rendering/0x00559D80_GraphicsStructures_ObjectNodeMesh_Render.cpp
// FUNCTION: 0x00559D80
void GraphicsStructures::ObjectNodeMesh::Render(void* context)
{
    char* self = (char*)this;
    if (*(unsigned*)(self - 0x28) > 0 && *(int*)(self - 0x2c) != 0) {
        ObjectNode* mesh = (ObjectNode*)(self - 0x180);
        *(char**)((char*)context + 0xe4) = (char*)mesh;
        void** vt = *(void***)this;
        ((void (__thiscall*)(void*))vt[16])(this);
        void** matVt = *(void***)*(void**)(self - 0x30);
        ((void (__thiscall*)(void*, void*, void*, int))matVt[2])(*(void**)(self - 0x30), mesh->GetDrawBatch(), context, *(int*)(self - 0x28));
    }
}

// From src/Rendering/0x00559DD0_GraphicsStructures_ObjectNodeMesh_RenderPasses.cpp
// FUNCTION: 0x00559DD0
void GraphicsStructures::ObjectNodeMeshSub::RenderPasses(void* context, int a, int b)
{
    char* base = reinterpret_cast<char*>(this);
    if (*reinterpret_cast<unsigned*>(base - 0x28) > 0) {
        ObjectNode* self = reinterpret_cast<ObjectNode*>(base - 0x180);
        *reinterpret_cast<ObjectNode**>(static_cast<char*>(context) + 0xe4) = self;
        (*reinterpret_cast<Graphics::MaterialObjectInstance**>(base - 0x30))->RenderPasses(
            self->GetDrawBatch(), context, *reinterpret_cast<void**>(base - 0x28),
            reinterpret_cast<Graphics::MaterialPass*>(a), b);
    }
}
