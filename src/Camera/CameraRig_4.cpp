#include "CameraRig.h"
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

class CameraBehaviour;

namespace World {
__declspec(align(16)) class HitResult {
public:
    int pad0[12];
    HitResult();
};

class World {
public:
    bool SweepCapsuleNearest(void* outPos, void* p0, void* p1, float radius, unsigned int mask, int mode);
};
}

class ClientExoApp {
public:
    char pad0[0x10C];
    World::World* world;
};
extern ClientExoApp* g_clientExoApp;

__declspec(align(16)) struct Vec4f {
    float x, y, z, w;
};

// From src/Camera/0x006C30D0_CameraRig_SetOrbit.cpp
// FUNCTION: 0x006C30D0
bool CameraRig::SetOrbit(const Vec4* a, float b, float c, float d, const Vec4* e)
{
    bool ok = false;
    CameraBehaviour* beh = (CameraBehaviour *)(FindBehaviour(2, 0));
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

// From src/Camera/0x006C3710_CameraRig_UpdatePullIn.cpp
// FUNCTION: 0x006C3710
void CameraRig::UpdatePullIn(float dt)
{
    CameraBehaviour* behaviour = (CameraBehaviour *)(FindBehaviour(2, 0));
    if (behaviour != 0) {
        struct Vec4u { float x, y, z, w; } centre;
        GetBehaviourCentre((float *)(&centre), behaviour);
        World::World* w = g_clientExoApp->world;
        if (w != 0) {
            World::HitResult hit;
            bool hitSomething = w->SweepCapsuleNearest(&hit, &centre, &rawPosition, 0.25f, 0x1024, 0);
            if (hitSomething) {
                ApplyPullInHit((const Math::Vector4f *)(&hit), dt);
            }
        }
    }
}
