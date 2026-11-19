// Candidate for 0x006C31A0 CameraRig::GetOrbitCentre. Check: python tools/daocheck.py <this file>

#include <xmmintrin.h>

class CameraRig {
public:
    char pad0[0x10];
    void* FindBehaviour(int a, int b);
    void* GetBehaviourCentre(void* out, void* record);
    void* GetOrbitCentre(void* out);
};

// FUNCTION: 0x006C31A0
void* CameraRig::GetOrbitCentre(void* out)
{
    float* o = (float*)out;
    o[0] = 0.0f;
    o[1] = 0.0f;
    o[2] = 0.0f;
    void* record = FindBehaviour(2, 0);
    if (record != 0) {
        struct Buf { int a, b, c, d; } local;
        void* p = GetBehaviourCentre(&local, record);
        *(__m128*)out = *(__m128*)p;
    }
    return out;
}
