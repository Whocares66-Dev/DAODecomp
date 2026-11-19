// Candidate for 0x006CA100 LookAt::SetTargetPosition.
#include <xmmintrin.h>

struct LookAt {
    char pad0[0x120];
    __m128 targetPosition;
    unsigned char hasTarget;
    char pad1[0x144 - 0x131];
    unsigned char dirty;

    void SetTargetPosition(unsigned char hasTarget, void *position);
};

// FUNCTION: 0x006CA100
void LookAt::SetTargetPosition(unsigned char hasTarget, void *position)
{
    this->hasTarget = hasTarget;
    if (position != 0) {
        targetPosition = *(__m128 *)position;
    }
    dirty = 1;
}
