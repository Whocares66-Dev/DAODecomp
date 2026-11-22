#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
// Supply the missing static declaration alongside Negate until Quaternion.h includes it.
#define Negate() Negate(); static void* __cdecl Slerp(void* out, void* a, void* b, float t)
#include "Quaternion.h"  // verified class header (tools/adopt.py)
#undef Negate

class AnimClip {
public:
    static float* __cdecl InterpolateRotationKeys(float* out, float t0, float t1, float x, float* q0, float* q1);
};

// FUNCTION: 0x00A38BF0
float* __cdecl AnimClip::InterpolateRotationKeys(float* out, float t0, float t1, float x, float* q0, float* q1)
{
    float t = (x - t0) / (t1 - t0);
    float d = Math::VectorUA4f::Dot4(q0, q1);
    if (d < 0.0f) {
        Quaternion::Slerp(out, q0, &((Quaternion*)q1)->Negate(), t);
    } else {
        Quaternion::Slerp(out, q0, q1, t);
    }
    return out;
}

