// Isolate the incidental owner declaration; this file defines Object's snap-point view.
#define Object ObjectNodeOwnerHeaderView
#include "GraphicsStructures/ObjectNode.h"
#include "Quaternion.h"
#undef Object

namespace GraphicsStructures {
class Object {
public:
    void GetSnapToPointRotation(float* out, unsigned int index);
private:
    int pad0[0xB8 / 4];
    ECBase::ECDynArray<ObjectNode*> snapToPointNodes;
};
}

// FUNCTION: 0x00547EF0
void GraphicsStructures::Object::GetSnapToPointRotation(float* out, unsigned int index)
{
    if (index < snapToPointNodes.size()) {
        ObjectNode* node = snapToPointNodes[index];
        Quaternion local;
        local.x = 0.0f;
        local.y = 0.0f;
        local.z = 0.0f;
        local.w = 1.0f;
        node->UpdateAndGetWorldRotation(&local.x);
        out[0] = local.x;
        out[1] = local.y;
        out[2] = local.z;
        out[3] = local.w;
        return;
    }
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    out[3] = 1.0f;
}
