#include "CCAreaOfEffectObject.h"
#include <xmmintrin.h>
#include "Quaternion.h"

namespace ECMemory {
void __cdecl Free(void* p);
}

class StateAnimator {
public:
    virtual void vf00(int flags);
};

// From src/Game/0x007E4720_CCAreaOfEffectObject_SetCreatorId.cpp
// FUNCTION: 0x007E4720
void CCAreaOfEffectObject::SetCreatorId(unsigned int creatorId)
{
    this->creatorId = creatorId;
}

// From src/Game/0x007E4730_CCAreaOfEffectObject_CornerFromLocal.cpp
// FUNCTION: 0x007E4730
void CCAreaOfEffectObject::CornerFromLocal(__m128* base, const Quaternion* q, float x, float y, __m128* out)
{
    float v[4];
    __declspec(align(16)) float r[4];
    v[0] = x;
    v[1] = y;
    v[2] = 0.0f;
    Vector3* rot = Quaternion::RotateVector(reinterpret_cast<Vector3*>(r), q, reinterpret_cast<const Vector3*>(v));
    __m128 sum = _mm_add_ps(*base, *(__m128*)rot);
    *out = sum;
}

// From src/Game/0x007E4780_CCAreaOfEffectObject_AIUpdate.cpp
// FUNCTION: 0x007E4780
void CCAreaOfEffectObject::AIUpdate(float arg)
{
    unsigned char index = 0;
    if (0 < this->stateCount) {
        unsigned int i = 0;
        do {
            if (this->stateFlags[i] > 0) {
                this->stateFlags[i] = 0;
                if (this->stateAnimIds[i] == 1) {
                    this->SetStateAnimation(2, index);
                }
            }
            index = index + 1;
            i = index;
        } while ((int)i < this->stateCount);
    }
    if (this->stateAnimator != 0 && this->stateAnimatorReady == 0) {
        this->stateAnimatorReady = 1;
    }
}

// From src/Game/0x007E45E0_CCAreaOfEffectObject_FreeStateBuffers.cpp
// FUNCTION: 0x007E45E0
void CCAreaOfEffectObject::FreeStateBuffers()
{
    if (this->stateFlags != 0) {
        ECMemory::Free(this->stateFlags);
        this->stateFlags = 0;
    }
    if (this->stateAnimIds != 0) {
        ECMemory::Free(this->stateAnimIds);
        this->stateAnimIds = 0;
    }
    if (this->stateBuffer2 != 0) {
        ECMemory::Free(this->stateBuffer2);
        this->stateBuffer2 = 0;
    }
    if (this->stateBuffer1 != 0) {
        ECMemory::Free(this->stateBuffer1);
        this->stateBuffer1 = 0;
    }
    if (this->stateBuffer0 != 0) {
        ECMemory::Free(this->stateBuffer0);
        this->stateBuffer0 = 0;
    }
    if (this->stateAnimator != 0) {
        this->stateAnimator->vf00(1);
        this->stateAnimator = 0;
    }
}
