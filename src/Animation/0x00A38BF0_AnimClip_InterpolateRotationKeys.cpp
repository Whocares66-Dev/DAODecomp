namespace Math {
class VectorUA4f {
public:
    static float __cdecl Dot4(float* a, float* b);
};
}

struct Quat4 {
    float x, y, z, w;
};

class Quaternion {
public:
    float* Negate(Quat4* out);
    static void* __cdecl Slerp(void* out, void* a, void* b, float t);
};

class AnimClip {
public:
    static float* __cdecl InterpolateRotationKeys(float* out, float t0, float t1, float x, float* q0, float* q1);
};

// FUNCTION: 0x00A38BF0
float* __cdecl AnimClip::InterpolateRotationKeys(float* out, float t0, float t1, float x, float* q0, float* q1)
{
    float t = (x - t0) / (t1 - t0);
    float d = Math::VectorUA4f::Dot4(q0, q1);
    Quat4 local;
    if (d < 0.0f) {
        Quaternion::Slerp(out, q0, ((Quaternion*)q1)->Negate(&local), t);
    } else {
        Quaternion::Slerp(out, q0, q1, t);
    }
    return out;
}
