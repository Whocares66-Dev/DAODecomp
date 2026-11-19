#include <xmmintrin.h>

struct Vec4 {
    __m128 v;
    __forceinline Vec4& operator=(const Vec4& o) { v = o.v; return *this; }
};

class CameraBehaviour {
public:
    char pad0[0x10];
    Vec4 position;
    char pad1[0x30 - 0x20];
    float f30;
    char pad2[0x40 - 0x34];
    float f40;
    char pad3[0x48 - 0x44];
    float f48;
    char pad4[0x50 - 0x4C];
    Vec4 f50;
};

class CameraRig {
public:
    char pad0[0x4C];
    float orbitFarRadius;
    CameraBehaviour* FindBehaviour(int a, int b);
    bool SetOrbit(const Vec4* a, float b, float c, float d, const Vec4* e);
};

// FUNCTION: 0x006C30D0
bool CameraRig::SetOrbit(const Vec4* a, float b, float c, float d, const Vec4* e)
{
    bool ok = false;
    CameraBehaviour* beh = FindBehaviour(2, 0);
    if (beh != 0) {
        beh->position = *a;
        beh->f30 = c;
        beh->f40 = b;
        beh->f48 = d;
        if (e) {
            beh->f50 = *e;
        }
        ok = true;
    }
    orbitFarRadius = c;
    return ok;
}
