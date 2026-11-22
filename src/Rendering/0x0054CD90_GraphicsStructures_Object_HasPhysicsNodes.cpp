#include "GraphicsStructures/PhysicsNodeFunctor.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {
inline IObjectNodeFunctor::~IObjectNodeFunctor() {}

class ObjectNode;

namespace ECBase {
template<class T> class ECDynArray {
public:
    void VectorClear(char clear);
    int unk0;
    T* first;
    T* last;
    T* end;
};
}

class Object {
public:
    bool HasPhysicsNodes();
    bool CollectNodes(void* filter, void* outNodes);
private:
    char pad0[0xB0];
    ECBase::ECDynArray<ObjectNode*> physicsNodes;
    char pad1[0xE0 - 0xC0];
    bool physicsNodesBuilt;
};
}

// FUNCTION: 0x0054CD90
bool GraphicsStructures::Object::HasPhysicsNodes()
{
    if (!physicsNodesBuilt) {
        physicsNodes.VectorClear('\0');
        PhysicsNodeFunctor functor;
        CollectNodes(&functor, &physicsNodes);
        physicsNodesBuilt = true;
    }
    ObjectNode** first = physicsNodes.first;
    int count;
    if (first == 0) {
        count = 0;
    } else {
        count = ((int)physicsNodes.last - (int)first) >> 2;
    }
    return count != 0;
}
