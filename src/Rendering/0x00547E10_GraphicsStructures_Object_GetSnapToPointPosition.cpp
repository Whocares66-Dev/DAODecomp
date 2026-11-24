// ObjectNode.h carries private copies of Object, Quaternion and Vector3: kept apart from the real ones.
#define Object ObjectNodeOwnerView
#define Quaternion ObjectNodeQuaternion
#define Vector3 ObjectNodeVector3
#include "GraphicsStructures/ObjectNode.h"
#undef Vector3
#undef Quaternion
#undef Object
#include "GraphicsStructures/Object.h"

// FUNCTION: 0x00547E10
void GraphicsStructures::Object::GetSnapToPointPosition(float* out, unsigned int index)
{
    if (index < snapToPointNodes.size()) {
        GraphicsStructures::ObjectNode* node = snapToPointNodes[index];
        Math::Vector4f local(0.0f, 0.0f, 0.0f, 1.0f);
        node->GetWorldTranslation(&local.x);
        local = *local.NormalizeW();
        *(Vector3*)out = *(const Vector3*)&local;  // a 12-byte copy (dword moves), not three float stores
        return;
    }
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
}
