#include <xmmintrin.h>
// Isolate the incidental declarations supplied by the ObjectNode header.
#define Vector3 ObjectNodeVector3
#define Vector4f ObjectNodeVector4f
#define Quaternion ObjectNodeQuaternion
#define ObjectNodeEmitter ObjectNodeEmitterHeaderView
#include "GraphicsStructures/ObjectNode.h"
#undef ObjectNodeEmitter
#undef Quaternion
#undef Vector4f
#undef Vector3
#include "Quaternion.h"

namespace GraphicsStructures {
class ObjectNodeEmitter : public ObjectNode {
public:
    char pad1[0x310 - 0x180];
    ObjectNodeEmitterBlueprint* volatile emitterBlueprint;
    char pad2[0x338 - 0x314];
    int switchMode;
    char pad3[0x380 - 0x33c];
    __m128 targetPosition;
    char pad4[0x418 - 0x390];
    ObjectNode* volatile targetNode;
    char pad5[0x450 - 0x41c];
    __m128 worldPosition;
    __m128 previousWorldPosition;
    __m128 inheritPosition;
    __m128 previousInheritPosition;
    volatile Quaternion worldRotation;
    volatile Quaternion inheritRotation;
    volatile Quaternion previousInheritRotationConjugate;

    void ResolveAttachPose(void* parentObject);
    void UpdateParentTransform();
    void UpdateMotionFrames(bool resetPrevious);
};

}

// FUNCTION: 0x00542440
void GraphicsStructures::ObjectNodeEmitter::UpdateMotionFrames(bool resetPrevious)
{

    _mm_store_ps((float*)&previousWorldPosition, worldPosition);
    previousInheritPosition = inheritPosition;
    volatile Quaternion* ir = &inheritRotation;
    Quaternion tmp;
    // This caller consumes the output pointer returned in EAX by the game ABI.
    typedef Quaternion* (Quaternion::*ConjugateResult)(Quaternion* __restrict);
    Quaternion* c = (((Quaternion*)ir)->*reinterpret_cast<ConjugateResult>(&Quaternion::Conjugate))(&tmp);
    previousInheritRotationConjugate.x = c->x;
    previousInheritRotationConjugate.y = c->y;
    previousInheritRotationConjugate.z = c->z;
    previousInheritRotationConjugate.w = c->w;
    if ((((unsigned char*)emitterBlueprint)[0x131] & 0x40) != 0) {
        if ((ObjectNode*&)targetNode != 0) {
            targetNode->GetWorldTranslationXYZ((float*)&targetPosition);
        }
    }
    GetWorldTranslationXYZ((float*)&worldPosition);
    volatile Quaternion* wr = &worldRotation;
    GetWorldRotation((float*)wr);
    switch (switchMode) {
    case 1:
        inheritPosition = worldPosition;
        ir->x = wr->x; ir->y = wr->y; ir->z = wr->z; ir->w = wr->w;
        break;
    case 2:
        parent->GetWorldTranslationXYZ((float*)&inheritPosition);
        parent->GetWorldRotation((float*)ir);
        break;
    case 3: {
        ObjectNode* p = parent;
        while (p->parent) { p = p->parent; }
        p->GetWorldTranslationXYZ((float*)&inheritPosition);
        p->GetWorldRotation((float*)ir);
        break;
    }
    case 4:
        ResolveAttachPose(0);
        break;
    case 5:
        UpdateParentTransform();
        break;
    }
    if (resetPrevious) {
        _mm_store_ps((float*)&previousWorldPosition, worldPosition);
        previousInheritPosition = inheritPosition;
        c = (((Quaternion*)ir)->*reinterpret_cast<ConjugateResult>(&Quaternion::Conjugate))(&tmp);
        previousInheritRotationConjugate.x = c->x;
        previousInheritRotationConjugate.y = c->y;
        previousInheritRotationConjugate.z = c->z;
        previousInheritRotationConjugate.w = c->w;
    }
}



