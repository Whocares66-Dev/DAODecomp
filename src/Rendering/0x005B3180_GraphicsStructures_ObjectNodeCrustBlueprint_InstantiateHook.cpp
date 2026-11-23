namespace GraphicsStructures {
class Object;
class ObjectNode;
class ObjectNodeBlueprint;
class ObjectNodeCrust;
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring;
template<class T> class vector {
protected:
    int unk0;
    T* first;
    T* last;
    T* capacityEnd;
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<void*> {
public:
    static T s_default;

    __forceinline unsigned size() const {
        if (!first)
            return 0;
        return static_cast<unsigned>(last - first);
    }

    __forceinline T& operator[](unsigned index) {
        if (index >= size())
            _invalid_parameter_noinfo();
        return reinterpret_cast<T*>(first)[index];
    }

    __forceinline T& At(unsigned index) {
        if (index < size())
            return (*this)[index];
        return s_default;
    }
};
}

#include "GraphicsStructures/ObjectNodeCrust.h"

namespace GraphicsStructures {

class Object {
public:
    void AddCrustNode(ObjectNodeCrust* crustNode);
};

class ObjectNodeBlueprint : public Graphics::IMemoryFootprint {
public:
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual ObjectNode* Instantiate(void** cursor, void* a2, Object* owner, Object* target, void* a5, void* a6) = 0;
    virtual unsigned GetNodeSize() = 0;
    virtual int GetTreeSize(int arg);
    virtual int GetFilteredTreeSize();
    virtual void ResolveTargetNode();
    virtual void ApplyMorph(void* morphHandle, const void* weights, char apply);
    virtual void vf20();
    virtual void CollectMaterialNames(std::vector<std::wstring>* names);
    virtual unsigned char GetUseVariationTint();
    virtual void CollectResourceFootprint(void* collector);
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
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    char pad4[0xF8 - 0x4];
    ECBase::ECDynArray<ObjectNodeBlueprint*> children;
    char pad108[0x124 - 0x108];
    void InitNode(Object* owner, void* a, ObjectNode* node, void* b);
};

class ObjectNodeCrustBlueprint : public ObjectNodeBlueprint {
public:
    char pad124[0xC];
    int hookID;
    virtual int GetHookID();
    virtual ObjectNode* InstantiateHook(void** cursor, void* a2, Object* owner, Object* target, void* a5, void* a6);
    virtual ~ObjectNodeCrustBlueprint();
    virtual void GetMemoryFootprint(int* size, int* extra);
    virtual ObjectNode* Instantiate(void** cursor, void* a2, Object* owner, Object* target, void* a5, void* a6);
    virtual unsigned GetNodeSize();
};

}

// FUNCTION: 0x005B3180
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNodeCrustBlueprint::InstantiateHook(
    void** cursor, void* a2, Object* owner, Object* target, void* a5, void* a6)
{
    ObjectNodeCrust* node = static_cast<ObjectNodeCrust*>(ObjectNodeCrust::Create(*cursor, owner, this));
    *cursor = static_cast<char*>(*cursor) + sizeof(ObjectNodeCrust);
    node->unk180 = hookID;
    InitNode(owner, a2, node, a6);

    const unsigned childCount = children.size();
    for (unsigned i = 0; i < childCount; ++i) {
        ObjectNode* child = children.At(i)->Instantiate(cursor, a2, owner, target, a5, a6);
        if (child) {
            node->AddChild(child);
        }
    }

    owner->AddCrustNode(node);
    return node;
}
