// ObjectNode.h declares only part of the owning Object interface.
#define ReleaseNodePhysicsActor(arg) ReleaseNodePhysicsActor(arg); void CollectResourceFootprint(void*)
#include "GraphicsStructures/ObjectNode.h"
#undef ReleaseNodePhysicsActor
namespace GraphicsStructures {
class Morph {
public:
    void VisitResources(void* visitor);
};

namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
    T* target;
    int unk4;
    T* GetDword_0x0();
};
}

struct ObjectFootprintFields {
    char pad0[0x50];
    ObjectNode* rootNode;
    char pad54[0x274 - 0x54];
    Multithreading::SynchSafePointer<Morph> morphRef;
};

}

// FUNCTION: 0x00543E30
void GraphicsStructures::Object::CollectResourceFootprint(void* visitor)
{
    ObjectFootprintFields* fields = reinterpret_cast<ObjectFootprintFields*>(this);
    if (fields->rootNode) {
        fields->rootNode->CollectResourceFootprint(visitor);
    }
    if (fields->morphRef.target) {
        fields->morphRef.GetDword_0x0()->VisitResources(visitor);
    }
}
