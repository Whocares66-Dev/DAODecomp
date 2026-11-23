#include <vector>
// The shared Object declaration omits this nonvirtual member.
#define ReleaseNodePhysicsActor(arg) ReleaseNodePhysicsActor(arg); void AddEmitterNode(ObjectNode* volatile node)
#include "GraphicsStructures/ObjectNode.h"
#undef ReleaseNodePhysicsActor

namespace Core {
class Core {
public:
    template<class T> int VectorIndexOf(T*);
};
}

// FUNCTION: 0x0054D7F0
void GraphicsStructures::Object::AddEmitterNode(ObjectNode* volatile node)
{
    ObjectNode* n = node;
    if (n->GetKind() != 6 && n->GetKind() != 7 &&
        n->GetKind() != 0x13 && n->GetKind() != 0x14)
        return;

    ObjectNodeStorage::Array<unsigned int>* emitters =
        reinterpret_cast<ObjectNodeStorage::Array<unsigned int>*>(&pad30[(0xA0 - 0x30) / 4]);
    if (reinterpret_cast<Core::Core*>(emitters)->VectorIndexOf( (unsigned int*)&node) == -1)
        emitters->push_back((unsigned int&)node);
}

