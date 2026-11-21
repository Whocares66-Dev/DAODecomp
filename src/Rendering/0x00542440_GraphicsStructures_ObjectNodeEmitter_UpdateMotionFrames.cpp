#include <xmmintrin.h>

__declspec(align(16)) struct Quaternion {
    volatile float x, y, z, w;
    Quaternion* Conjugate(Quaternion* __restrict out);
};

namespace GraphicsStructures {

class ObjectNodeEmitterBlueprint {
public:
    char pad0[0x131];
    unsigned char flags131;
};

class ObjectNode {
public:
    virtual ~ObjectNode();
    virtual void GetModelSpaceMatrix();
    virtual void GetWorldTranslation(float* pos4);
    virtual void GetWorldRotation(float* quat4);
    virtual void UpdateAndGetWorldTranslation(float* pos4);
    virtual void UpdateAndGetWorldRotation(float* quat4);
    virtual void EnsureTransformsUpdated();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void GetWorldTranslationXYZ(float* xyz);
    char pad0[0x170 - 4];
    ObjectNode* parent;
};

class ObjectNodeEmitter : public ObjectNode {
public:
    char pad1[0x310 - 0x174];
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
    Quaternion worldRotation;
    Quaternion inheritRotation;
    Quaternion previousInheritRotationConjugate;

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
    Quaternion* ir = &inheritRotation;
    Quaternion tmp;
    Quaternion* c = ir->Conjugate(&tmp);
    previousInheritRotationConjugate.x = c->x;
    previousInheritRotationConjugate.y = c->y;
    previousInheritRotationConjugate.z = c->z;
    previousInheritRotationConjugate.w = c->w;
    if ((emitterBlueprint->flags131 & 0x40) != 0) {
        if ((ObjectNode*&)targetNode != 0) {
            targetNode->GetWorldTranslationXYZ((float*)&targetPosition);
        }
    }
    GetWorldTranslationXYZ((float*)&worldPosition);
    Quaternion* wr = &worldRotation;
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
        c = ir->Conjugate(&tmp);
        previousInheritRotationConjugate.x = c->x;
        previousInheritRotationConjugate.y = c->y;
        previousInheritRotationConjugate.z = c->z;
        previousInheritRotationConjugate.w = c->w;
    }
}



