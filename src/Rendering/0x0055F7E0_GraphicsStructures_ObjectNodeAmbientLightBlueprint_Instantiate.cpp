#include <intrin.h>
namespace ECBase {
template<class T> class ECDynArray {
public:
    void* proxy;
    T* first;
    T* last;
    static T s_default;
    unsigned size() const {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
    T& operator[](unsigned i) {
        T* p = first;
        if (i < size()) {
            _ReadWriteBarrier();
            return p[i];
        }
        return s_default;
    }
};
}

namespace GraphicsStructures {

class ObjectNode {
public:
    void AddChild(ObjectNode* child);
};

class Object {
public:
    void AddLightNode(void* lightInterface);
};

class ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void* Instantiate(void** cursor, void* aux, void* owner, void* crustTarget, void* objectBlueprint, void* arg6) = 0;
    virtual void GetNodeSize() = 0;
    virtual int GetTreeSize(int arg);
    virtual int GetFilteredTreeSize();
    virtual void ResolveTargetNode();
    virtual void ApplyMorph(void* morphHandle, const void* weights, char apply);
    virtual void vf20();
    virtual void CollectMaterialNames(void* names);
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

    char pad4[0xf8 - 4];
    ECBase::ECDynArray<ObjectNodeBlueprint*> children;
    void InitNode(void* owner, void* a, void* node, void* b);
};

struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};

class ObjectNodeAmbientLightBlueprint : public ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeAmbientLightBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void* Instantiate(void** cursor, void* aux, void* owner, void* crustTarget, void* objectBlueprint, void* arg6);
    virtual void GetNodeSize();
    virtual void vf3C();
    virtual void vf78();

    static void* ConstructNode(void* memory, void* owner, void* blueprint);

    char pad0[0x130 - 0x104];
    Vector4f color;
};

}

// FUNCTION: 0x0055F7E0
void* GraphicsStructures::ObjectNodeAmbientLightBlueprint::Instantiate(void** cursor, void* aux, void* owner, void* crustTarget, void* objectBlueprint, void* arg6)
{
    ObjectNode* node = (ObjectNode*)ConstructNode(*cursor, owner, this);
    *cursor = (char*)*cursor + 0x1b0;
    *(Vector4f*)((char*)node + 0x1a0) = color;
    InitNode(owner, aux, node, arg6);
    ((char*)node)[0x178] = 1;
    ((char*)node)[0x196] = GetUseVariationTint();

    unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i) {
        void* child = children[i]->Instantiate(cursor, aux, owner, crustTarget, objectBlueprint, arg6);
        if (child != 0) {
            node->AddChild((ObjectNode*)child);
        }
    }
    ((Object*)owner)->AddLightNode((char*)node + 0x180);
    return node;
}
