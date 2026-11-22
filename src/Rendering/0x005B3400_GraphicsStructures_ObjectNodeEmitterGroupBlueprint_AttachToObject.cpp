#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
namespace Graphics {
class IRenderableNode {
public:
    virtual ~IRenderableNode();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual unsigned int GetKind();
    void SyncUmbraProperties(unsigned int oldFlags);
    char pad0[0x20];
    unsigned int flags;
};
}

namespace GraphicsStructures {
class ObjectNodeEmitterGroup {
public:
    void AddEmitter(unsigned int emitterNode);
};

class ObjectNodeEmitterGroupBlueprint : public ObjectNodeBlueprint {
public:
    ObjectNodeEmitterGroupBlueprint();
    virtual ~ObjectNodeEmitterGroupBlueprint();
    virtual void GetMemoryFootprint(int* size, int* extra);
    virtual void AttachToObject(void* a1, void* groupNode);
};
}

// FUNCTION: 0x005B3400
void GraphicsStructures::ObjectNodeEmitterGroupBlueprint::AttachToObject(void* a1, void* groupNode)
{
    GraphicsStructures::ObjectNode* node = (GraphicsStructures::ObjectNode*)groupNode;
    unsigned int count = node->GetChildCount();
    for (unsigned int index = 0; index < count; ++index) {
        GraphicsStructures::ObjectNode* child = (GraphicsStructures::ObjectNode*)node->GetChild(index);
        Graphics::IRenderableNode* n = reinterpret_cast<Graphics::IRenderableNode* (__thiscall*)(GraphicsStructures::ObjectNode*)>((*reinterpret_cast<void***>(child))[11])(child);
        if (n != 0 && ((n->GetKind() & 6) != 0 || (n->GetKind() & 7) != 0 ||
                       (n->GetKind() & 0x13) != 0 || (n->GetKind() & 0x14) != 0)) {
            GraphicsStructures::ObjectNodeEmitter* emitter = (GraphicsStructures::ObjectNodeEmitter*)((char*)n - 0x180);
            ((GraphicsStructures::ObjectNodeEmitterGroup*)groupNode)->AddEmitter((unsigned int)emitter);
            Graphics::IRenderableNode& r = *reinterpret_cast<Graphics::IRenderableNode*>((char*)emitter + 0x180);
            unsigned int oldFlags = r.flags;
            unsigned int newFlags = oldFlags | 0x8000;
            r.flags = newFlags;
            if (newFlags != oldFlags) {
                r.SyncUmbraProperties(oldFlags);
            }
        }
    }
}
