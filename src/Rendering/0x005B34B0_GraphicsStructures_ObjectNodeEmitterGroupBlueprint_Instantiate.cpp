#include "Graphics/IMemoryFootprint.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

namespace Graphics {
class IRenderableNode {
public:
    virtual int GetPrimitiveCount();
    char pad4[0x28];
};

class MaterialObjectInstance {
public:
    virtual ~MaterialObjectInstance();
};

class MaterialObjectManager {
public:
    static MaterialObjectManager* Get();
    MaterialObjectInstance* CreateInstance(const std::wstring& name);
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& checked(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned i) {
        if (!first || i >= size()) return s_default;
        return checked(i);
    }
};
}

namespace GraphicsStructures {

class Object;
class ObjectNodeEmitterGroupBlueprint;

class ObjectNode {
public:
    virtual ~ObjectNode();
    char pad4[0x150 - 4];
    Graphics::MaterialObjectInstance* materialInstance;
    char pad1[0x180 - 0x154];
    void AddChild(ObjectNode* child);
};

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
    node->materialInstance = mgr->CreateInstance(unk130);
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
