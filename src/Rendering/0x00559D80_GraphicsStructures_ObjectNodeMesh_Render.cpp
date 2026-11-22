#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
namespace Graphics {

}

namespace GraphicsStructures {


class ObjectNodeMesh {
public:
    void Render(void* context);
};
}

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
