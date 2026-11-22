#include <intrin.h>
#include "Graphics/IMemoryFootprint.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Animation {
template<class T> class RandomWaveController {
public:
    char pad0[0x30];
    __forceinline static void* operator new(unsigned, void* addr) { return addr; }
    RandomWaveController(float* a, float* b, float c, float d, float e);
};
}


template<class T> struct RawStorage {
    T* ptr;
    __forceinline RawStorage() : ptr(static_cast<T*>(::operator new(sizeof(T)))) {}
    __forceinline ~RawStorage() { ::operator delete(ptr); }
};
template<class T, class N, class BP> struct Constructed {
    RawStorage<T> storage;
    __forceinline Constructed(N* node, BP* blueprint) {
        T* result = new (storage.ptr) T(&node->flickerMultiplier, &node->flickerMultiplier, blueprint->field_0x148, blueprint->field_0x14C, blueprint->field_0x150);
        _ReadWriteBarrier();
        storage.ptr = result;
    }
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    void* proxy;
    T* first;
    T* last;
    T* end;
    static T s_default;
    unsigned size() const { return first == 0 ? 0 : static_cast<unsigned>(last - first); }
    __forceinline T& checked(unsigned i) {
        if (i >= size()) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned i) {
        if (!first || i >= size()) return s_default;
        return checked(i);
    }
};
}

namespace std {
template<class T> class vector {
public:
    int pad[4];
    void push_back(const T& v);
};
}

struct ControllerSlot { void* ptr; };

namespace GraphicsStructures {

class ObjectNode {
public:
    void AddChild(ObjectNode* child);
};

class ObjectNodePointLight : public ObjectNode {
public:
    char pad0[0x178];
    unsigned char flag178;
    char pad179[7];
    int unk180[3];
    int affectDomain;
    int mmhId;
    char pad194;
    unsigned char canBeOccluded;
    unsigned char useVariationTint;
    unsigned char version;
    char pad198[0x1b0 - 0x198];
    float radius;
    char pad1b4[0x1bc - 0x1b4];
    float flickerMultiplier;
    void SetColor(const float* colour);
};

class Object {
public:
    char pad0[0x1ac];
    std::vector<unsigned int> unk1AC;
    void AddLightNode(void* lightInterface);
};

class ObjectNodeBlueprint : public Graphics::IMemoryFootprint {
public:
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual ObjectNode* Instantiate(void** p1, void* p2, Object* p3, void* p4, void* p5, ControllerSlot p6);
    virtual int GetNodeSize();
    virtual int GetTreeSize(int arg);
    virtual int GetFilteredTreeSize();
    virtual void ResolveTargetNode();
    virtual void ApplyMorph(void* morphHandle, const void* weights, char apply);
    virtual void vf20();
    virtual void CollectMaterialNames(void* names);
    virtual bool GetUseVariationTint();
    char pad0[0xf8 - 4];
    ECBase::ECDynArray<ObjectNodeBlueprint*> children;
    void InitNode(void* owner, void* a, void* node, void* b);
};

class ObjectNodePointLightBlueprint : public ObjectNodeBlueprint {
public:
    virtual ~ObjectNodePointLightBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual ObjectNode* Instantiate(void** p1, void* p2, Object* p3, void* p4, void* p5, ControllerSlot p6);
    virtual int GetNodeSize();
    virtual bool GetUseVariationTint();
    char pad1[0x130 - 0x108];
    float v130[4];
    float field_0x140;
    char pad3[0x148 - 0x144];
    float field_0x148;
    float field_0x14C;
    float field_0x150;
    int field_0x154;
    int field_0x158;
    bool isStatic;
    volatile bool field_0x15D;
    volatile bool field_0x15E;
    char useVariationTint;
    static void* __cdecl ConstructNode(void* memory, void* owner, void* blueprint);
};

}

// FUNCTION: 0x0055FAC0
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNodePointLightBlueprint::Instantiate(
    void** cursor, void* context, Object* volatile object, void* crustTarget,
    void* objectBlueprint, ControllerSlot arg6)
{
    Object* owner = object;
    ObjectNodePointLight* node = static_cast<ObjectNodePointLight*>(ConstructNode(*cursor, owner, this));
    *cursor = static_cast<char*>(*cursor) + sizeof(ObjectNodePointLight);
    node->SetColor(v130);
    node->radius = field_0x140;
    node->affectDomain = field_0x158;
    const int mmhId = field_0x154;
    node->mmhId = mmhId;
    bool flag = field_0x15E;
    node->canBeOccluded = flag;
    flag = field_0x15D;
    node->version = flag;
    bool tint = GetUseVariationTint();
    void* aux = context;
    node->useVariationTint = tint;
    InitNode(owner, aux, node, arg6.ptr);
    node->flag178 = 1;

    unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i) {
        ObjectNode* child = children[i]->Instantiate(cursor, context, owner, crustTarget, objectBlueprint, arg6);
        if (child) node->AddChild(child);
    }
    if (field_0x148 > 0.0f) {
        typedef Constructed<Animation::RandomWaveController<float>, ObjectNodePointLight, ObjectNodePointLightBlueprint> Allocation;
        reinterpret_cast<Allocation*>(&arg6)->Constructed::Constructed(node, this);
        owner->unk1AC.push_back(reinterpret_cast<const unsigned int&>(arg6));
    }
    owner->AddLightNode(&node->unk180);
    return node;
}
