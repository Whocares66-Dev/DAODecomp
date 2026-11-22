#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {



class DrawTarget {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Draw(void* batch, void* context, int flag);
};

class ObjectNodeEmitterSpriteLinked {
public:
    void Render(void* context);
private:
    char pad0[0x360];
    float unk360;
    char pad1[0x38c - 0x364];
    unsigned char unk38c;
};

}

// FUNCTION: 0x00584790
void GraphicsStructures::ObjectNodeEmitterSpriteLinked::Render(void* context)
{
    float zero = 0.0f;
    if (this->unk360 > zero) {
        GraphicsStructures::ObjectNode* node = (GraphicsStructures::ObjectNode*)((char*)this - 0x180);
        unsigned int r = ((unsigned int (__thiscall*)(void*))(*(void***)node)[0x9c / 4])(node);
        if (r > 0 && this->unk38c == 1) {
            ((GraphicsStructures::DrawTarget*)*(void**)((char*)this - 0x30))->Draw(node->GetDrawBatch(), context, 1);
        }
    }
}
