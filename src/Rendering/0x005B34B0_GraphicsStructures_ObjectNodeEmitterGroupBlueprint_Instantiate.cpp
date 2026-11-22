#include "Graphics/MaterialObjectManager.h"

// These supporting declarations belong to independent, partial header layouts.
// Keep their names separate from the fuller blueprint and owner declarations below.
#define wstring ObjectNodeWideString
#define IMemoryFootprint ObjectNodeMemoryFootprint
#define Object ObjectNodeOwnerLayout
#define ObjectNodeBlueprint ObjectNodeBlueprintLayout
#include "GraphicsStructures/ObjectNode.h"
#undef ObjectNodeBlueprint
#undef Object
#undef IMemoryFootprint
#undef wstring

namespace Graphics {
class IRenderableNode {
public:
    virtual int GetPrimitiveCount();
    char pad4[0x28];
};

}

namespace GraphicsStructures {

class Object;
class ObjectNodeEmitterGroupBlueprint;

class ObjectNodeEmitterGroup : public ObjectNode, public Graphics::IRenderableNode {
public:
    ObjectNodeEmitterGroupBlueprint* blueprint;
};

class Object {
public:
    void AddRenderableNode(Graphics::IRenderableNode* nodeInterface);
};

class ObjectNodeBlueprint : public Graphics::IMemoryFootprint {
public:
    ObjectNodeBlueprint();
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* size, int* extra);
    virtual ObjectNode* Instantiate(void** cursor, void* a2, Object* owner, void* a4, void* a5, void* a6);
    virtual int GetNodeSize();
    char pad0[0xF8 - 4];
    ECBase::ECDynArray<ObjectNodeBlueprint*> children;
    char pad1[0x130 - 0x108];
    void InitNode(Object* owner, void* a, ObjectNode* node, void* b);
};

class ObjectNodeEmitterGroupBlueprint : public ObjectNodeBlueprint {
public:
    ObjectNodeEmitterGroupBlueprint();
    virtual ~ObjectNodeEmitterGroupBlueprint();
    virtual void GetMemoryFootprint(int* size, int* extra);
    virtual ObjectNode* Instantiate(void** cursor, void* a2, Object* owner, void* a4, void* a5, void* a6);
    virtual int GetNodeSize();
    static ObjectNodeEmitterGroup* ConstructNode(void* memory, Object* owner, ObjectNodeEmitterGroupBlueprint* blueprint);
    std::wstring unk130;
};
}

// FUNCTION: 0x005B34B0
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNodeEmitterGroupBlueprint::Instantiate(void** cursor, void* a2, Object* owner, void* a4, void* a5, void* a6)
{
    ObjectNodeEmitterGroup* node = ConstructNode(*cursor, owner, this);
    *cursor = static_cast<char*>(*cursor) + GetNodeSize();
    node->blueprint = this;
    InitNode(owner, a2, node, a6);
    Graphics::MaterialObjectManager* mgr = Graphics::MaterialObjectManager::Get();
    if (node->materialInstance != 0) {
        delete node->materialInstance;
    }
    node->materialInstance = static_cast<Graphics::MaterialObjectInstance*>(mgr->CreateInstance(&unk130));
    const unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i) {
        ObjectNode* child = children[i]->Instantiate(cursor, a2, owner, a4, a5, a6);
        if (child != 0) {
            node->AddChild(child);
        }
    }
    owner->AddRenderableNode(&static_cast<Graphics::IRenderableNode&>(*node));
    return node;
}
