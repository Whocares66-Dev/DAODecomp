// Supply the missing nonvirtual members while keeping the shared class layouts.
#define ReleaseNodePhysicsActor(arg) ReleaseNodePhysicsActor(arg); void GetSnapToPointPosition(float*, unsigned)
#define VECTOR_CTOR_ARG_
#define VECTOR_CTOR_ARG_float float
#define VECTOR_CTOR_ARG_bool bool); Vector4f* NormalizeW(
#define Vector4f(first, ...) Vector4f(VECTOR_CTOR_ARG_ ## first, __VA_ARGS__)
#include "GraphicsStructures/ObjectNode.h"
#undef Vector4f
#undef VECTOR_CTOR_ARG_bool
#undef VECTOR_CTOR_ARG_float
#undef VECTOR_CTOR_ARG_
#undef ReleaseNodePhysicsActor

namespace Math {
struct Vector3f {
    float x;
    float y;
    float z;
};
}
struct SnapPointStorage {
    char prefix[0xB8];
    ECBase::ECDynArray<GraphicsStructures::ObjectNode*> nodes;
};
// FUNCTION: 0x00547E10
void GraphicsStructures::Object::GetSnapToPointPosition(float* out, unsigned int index)
{
    SnapPointStorage* storage = reinterpret_cast<SnapPointStorage*>(this);
    if (index < storage->nodes.size()) {
        GraphicsStructures::ObjectNode* node = storage->nodes[index];
        Math::Vector4f local;
        local.x = 0.0f;
        local.y = 0.0f;
        local.z = 0.0f;
        local.w = 1.0f;
        node->GetWorldTranslation(&local.x);
        Math::Vector4f* r = local.NormalizeW();
        if (&local != r)
            local = *r;
        *(Math::Vector3f*)out = *(Math::Vector3f*)&local;
        return;
    }
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
}
