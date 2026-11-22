#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
namespace Graphics {

}

namespace GraphicsStructures {


class ObjectNodeCloth {
public:
    void UploadSimulationResults();
    void Render(void* renderContext);
};
}

// FUNCTION: 0x00564700
void GraphicsStructures::ObjectNodeCloth::Render(void* renderContext)
{
    char* self = (char*)this;
    if (self[0x2c4] != 0) {
        reinterpret_cast<ObjectNodeCloth*>(self - 0x180)->UploadSimulationResults();
    }
    if (self[0x2c5] != 0) {
        void** vt = *(void***)this;
        ((void (__thiscall*)(void*))vt[16])(this);
        ObjectNode* node = reinterpret_cast<ObjectNode*>(self - 0x180);
        void** matVt = *(void***)*(void**)(self - 0x30);
        ((void (__thiscall*)(void*, void*, void*, int))matVt[2])(*(void**)(self - 0x30), node->GetDrawBatch(), renderContext, *(int*)(self - 0x28));
    }
}
