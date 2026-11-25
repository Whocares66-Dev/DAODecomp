#include "CameraRig.h"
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
