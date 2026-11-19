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
class ObjectNode {
public:
    virtual ~ObjectNode();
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
    virtual Graphics::IRenderableNode* GetRenderableNode();
    unsigned int GetChildCount();
    void* GetChild(unsigned int index);
};

class ObjectNodeEmitter {
public:
    char pad0[0x180];
    Graphics::IRenderableNode renderable;
};

class ObjectNodeEmitterGroup {
public:
    void AddEmitter(unsigned int emitterNode);
};

class ObjectNodeBlueprint {
public:
    ObjectNodeBlueprint();
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* size, int* extra);
    char pad0[0x130 - 4];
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
        Graphics::IRenderableNode* n = child->GetRenderableNode();
        if (n != 0 && ((n->GetKind() & 6) != 0 || (n->GetKind() & 7) != 0 ||
                       (n->GetKind() & 0x13) != 0 || (n->GetKind() & 0x14) != 0)) {
            GraphicsStructures::ObjectNodeEmitter* emitter = (GraphicsStructures::ObjectNodeEmitter*)((char*)n - 0x180);
            ((GraphicsStructures::ObjectNodeEmitterGroup*)groupNode)->AddEmitter((unsigned int)emitter);
            Graphics::IRenderableNode& r = emitter->renderable;
            unsigned int oldFlags = r.flags;
            unsigned int newFlags = oldFlags | 0x8000;
            r.flags = newFlags;
            if (newFlags != oldFlags) {
                r.SyncUmbraProperties(oldFlags);
            }
        }
    }
}
