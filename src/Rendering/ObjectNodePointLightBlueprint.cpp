#include "GraphicsStructures/ObjectNodePointLight.h" // verified class header (tools/adopt.py)
#include <new>
#include "GraphicsStructures/ObjectNodePointLight.h"
#include <intrin.h>

namespace Animation
{
template <class T> class RandomWaveController
{
public:
    char pad0[0x30];
    // RawStorage releases the allocation if construction throws.
    static void operator delete(void* p) { ::operator delete(p); }
    RandomWaveController(float* a, float* b, float c, float d, float e);
};
}

template <class T> struct RawStorage {
    T* ptr;
    __forceinline RawStorage()
        : ptr(static_cast<T*>(::operator new(sizeof(T))))
    {
    }
    __forceinline ~RawStorage() { ::operator delete(ptr); }
};
template <class T, class N, class BP> struct Constructed {
    RawStorage<T> storage;
    __forceinline Constructed(N* node, BP* blueprint)
    {
        T* result = new (storage.ptr) T(&node->flickerMultiplier, &node->flickerMultiplier, blueprint->flicker[0],
            blueprint->flicker[1], blueprint->flicker[2]);
        _ReadWriteBarrier();
        storage.ptr = result;
    }
};

// From src/Rendering/0x0055F220_GraphicsStructures_ObjectNodePointLightBlueprint_ConstructNode.cpp
// FUNCTION: 0x0055F220
void* __cdecl GraphicsStructures::ObjectNodePointLightBlueprint::ConstructNode(
    void* memory, void* owner, void* blueprint)
{
    return new (memory) ObjectNodePointLight((Object*)owner, (ObjectNodeBlueprint*)blueprint);
}

// From src/Rendering/0x0055FAC0_GraphicsStructures_ObjectNodePointLightBlueprint_Instantiate.cpp
// FUNCTION: 0x0055FAC0
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNodePointLightBlueprint::Instantiate(char** cursor,
    void* context, Object* volatile object, Object* crustTarget, ObjectBlueprint* objectBlueprint, int* readerWord)
{
    Object* o = object;
    ObjectNodePointLight* node = static_cast<ObjectNodePointLight*>(ConstructNode(*cursor, o, this));
    *cursor = *cursor + sizeof(ObjectNodePointLight);
    node->SetColor(color);
    node->radius = radius;
    node->affectDomain = affectDomain;
    const int id = mmhId;
    node->mmhId = id;
    bool flag = canBeOccluded;
    node->canBeOccluded = flag;
    flag = version;
    node->version = flag;
    unsigned char tint = GetUseVariationTint();
    void* aux = context;
    node->useVariationTint = tint;
    InitNode(o, aux, node, readerWord);
    node->instantiated = 1;

    unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i) {
        ObjectNode* child = children[i]->Instantiate(cursor, context, o, crustTarget, objectBlueprint, readerWord);
        if (child)
            node->AddChild(child);
    }
    if (flicker[0] > 0.0f) {
        typedef Constructed<Animation::RandomWaveController<float>, ObjectNodePointLight, ObjectNodePointLightBlueprint>
            Allocation;
        reinterpret_cast<Allocation*>(&readerWord)->Constructed::Constructed(node, this);
        o->controllers.push_back(reinterpret_cast<Animation::ProceduralController* const&>(readerWord));
    }
    o->AddLightNode(static_cast<ILight*>(node));
    return node;
}
