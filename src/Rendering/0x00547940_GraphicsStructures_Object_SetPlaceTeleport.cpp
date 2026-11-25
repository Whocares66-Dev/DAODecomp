#include <xmmintrin.h>
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "Physics/PhysicsObject.h"

__declspec(align(16)) struct AlignedVec4f {
    float x;
    float y;
    float z;
    float w;
};

// FUNCTION: 0x00547940
void GraphicsStructures::Object::SetPlaceTeleport(const Math::Vector4f* place)
{
    Math::Vector4f* pVVar1 = &this->place;
    if (pVVar1 != place) {
        *pVVar1 = *place;
    }
    placeChanged = true;
    transformsPending = true;
    if (physicsObject != 0) {
        Math::Vector4f& last = lastPlace;
        float fVar3 = last.w != 0.0f ? 1.0f / last.w : 1.0f;
        AlignedVec4f B;
        B.x = last.x * fVar3;
        B.y = last.y * fVar3;
        B.z = last.z * fVar3;
        float inv = place->w != 0.0f ? 1.0f / place->w : 1.0f;
        AlignedVec4f A;
        A.x = place->x * inv;
        A.y = place->y * inv;
        A.z = place->z * inv;
        *(__m128*)&B = _mm_sub_ps(*(__m128*)&A, *(__m128*)&B);
        Physics::PhysicsObject* phys = physicsObject;
        phys->SetPosition(&B.x);
    }
    if (emitters.InlineSize() != 0) {
        transformsPending = true;
        EnsureTransformsUpdated();
        unsigned int uVar4 = 0;
        while (uVar4 < emitters.InlineSize()) {
            emitters[uVar4]->UpdateMotionFrames(true);
            uVar4 = uVar4 + 1;
        }
    }
    if (&lastPlace != pVVar1) {
        int* dst = (int*)&lastPlace;
        int* src = (int*)pVVar1;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
    }
}
