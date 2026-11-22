// ObjectNode.h defines Object but omits this nonvirtual member.
#define ReleaseNodePhysicsActor(actor) ReleaseNodePhysicsActor(actor); void SetClothSimulationInTree(bool, void*)
#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
#undef ReleaseNodePhysicsActor

namespace GraphicsStructures {

class ObjectNodeCloth {
public:
    void EnableSimulation();
    void DisableSimulation();
};

}

// FUNCTION: 0x005429E0
void GraphicsStructures::Object::SetClothSimulationInTree(bool enable, void* node)
{
    ObjectNode* n = static_cast<ObjectNode*>(node);
    if (n->GetKind() == 10) {
        if (enable) {
            static_cast<ObjectNodeCloth*>(node)->EnableSimulation();
        } else {
            static_cast<ObjectNodeCloth*>(node)->DisableSimulation();
        }
    }
    unsigned int count = n->GetChildCount();
    unsigned int index = 0;
    if (count > 0) {
        do {
            void* child = n->GetChild(index);
            SetClothSimulationInTree(enable, child);
            ++index;
        } while (index < count);
    }
}
