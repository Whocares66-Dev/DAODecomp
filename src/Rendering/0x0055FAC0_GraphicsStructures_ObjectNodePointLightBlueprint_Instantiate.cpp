#include <vector>
#include <intrin.h>
// The node header exposes only the owner and blueprint members used by nodes.
#define Object NodeOwnerView
#define ObjectNodeBlueprint NodeBlueprintView
#include "GraphicsStructures/ObjectNode.h"
#undef ObjectNodeBlueprint
#undef Object

// The light header carries partial views of the node and its interfaces.
namespace LightGraphics { using ::Graphics::IMemoryFootprint; using ::Graphics::IAnimatableNode; }
namespace LightPhysics { using ::Physics::ISimulatableNode; }
#define Graphics LightGraphics
#define Physics LightPhysics
#define FacialAnimation LightFacialAnimation
#define Math LightMath
#define Object LightOwnerView
#define ObjectNode LightNodeView
#define ObjectNodePointLightBlueprint LightBlueprintView
#include "GraphicsStructures/ObjectNodePointLight.h"
#undef ObjectNodePointLightBlueprint
#undef ObjectNode
#undef Object
#undef Math
#undef FacialAnimation
#undef Physics
#undef Graphics

namespace Animation {
template<class T> class RandomWaveController {
public:
    char pad0[0x30];
    // RawStorage releases the allocation if construction throws.
    static void operator delete(void* p) { ::operator delete(p); }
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

struct ControllerSlot { void* ptr; };

namespace GraphicsStructures {

class Object : public NodeOwnerView {
public:
    void AddLightNode(void* lightInterface);
    ObjectNodeStorage::Array<unsigned int>& Controllers() {
        return *reinterpret_cast<ObjectNodeStorage::Array<unsigned int>*>(reinterpret_cast<char*>(this) + 0x1ac);
    }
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
    reinterpret_cast<ObjectNode*>(node)->instantiated = 1;

    unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i) {
        ObjectNode* child = children[i]->Instantiate(cursor, context, owner, crustTarget, objectBlueprint, arg6);
        if (child) reinterpret_cast<ObjectNode*>(node)->AddChild(child);
    }
    if (field_0x148 > 0.0f) {
        typedef Constructed<Animation::RandomWaveController<float>, ObjectNodePointLight, ObjectNodePointLightBlueprint> Allocation;
        reinterpret_cast<Allocation*>(&arg6)->Constructed::Constructed(node, this);
        owner->Controllers().push_back(reinterpret_cast<const unsigned int&>(arg6));
    }
    owner->AddLightNode(static_cast<ILight*>(node));
    return reinterpret_cast<ObjectNode*>(node);
}
