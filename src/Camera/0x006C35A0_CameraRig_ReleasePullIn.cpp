#include <xmmintrin.h>
#include <math.h>



namespace World {
class HitResult {
public:
    int pad0[12];
    HitResult();
};
class World {
public:
    bool SweepCapsuleNearest(HitResult* hit, const void* from, const void* to, float radius, unsigned int mask, int mode);
};
}

class ClientExoApp {
public:
    char pad0[0x10c];
    World::World* world;
};

extern ClientExoApp* g_clientExoApp;

struct __declspec(align(16)) Vec4f {
    float x, y, z, w;
};

class CameraRig {
public:
    char pad0[0x30];
    int collisionMode;
    float pullIn;
    float pullInReleaseSpeed;
    bool pullInReleaseAllowed;
    char pad1[0x70 - 0x3d];
    __m128 finalPosition;
    __m128 rawPosition;
    void* GetOrbitDirection(void* out);
    void ClearPullIn();
    void ReleasePullIn(float dt);
};

namespace Vector3 {
void* Scale3(void* out, const float* v, float s);
}

// FUNCTION: 0x006C35A0
void CameraRig::ReleasePullIn(float dt)
{
    static float s_releaseSpeedRate = 10.0f;
    static volatile float s_releaseRateMode2Scale = 30.0f;
    static float s_releaseSpeedMax = 15.0f;
    if (!pullInReleaseAllowed) {
        return;
    }

    if (pullIn > 1e-6f) {
        float local78 = pullInReleaseSpeed < s_releaseSpeedMax ? pullInReleaseSpeed : s_releaseSpeedMax;
        local78 = pullIn - local78 * dt;
        if (!(local78 > 0.0f)) {
            local78 = 0.0f;
        }
        if (collisionMode == 1 && (fabsf(local78 - pullIn) > 1e-6f)) {
            World::World* w = g_clientExoApp->world;
            if (w != 0) {
                Vec4f local70;
                GetOrbitDirection(&local70);
                Vec4f local60;
                Vec4f local50;
                float* pfVar3 = (float*)Vector3::Scale3(&local50, &local70.x, local78);
                _mm_store_ps(&local60.x, _mm_add_ps(rawPosition, *(__m128*)pfVar3));
                World::HitResult hit;
                if (w->SweepCapsuleNearest(&hit, &finalPosition, &local60, 0.25f, 0x1024, 0)) {
                    pullInReleaseSpeed = 0.0f;
                    return;
                }
            }
        }
        pullIn = local78;
        local78 = s_releaseSpeedRate;
        if (collisionMode == 2) {
            local78 = s_releaseRateMode2Scale * local78;
        }
        pullInReleaseSpeed = local78 * dt + pullInReleaseSpeed;
        return;
    }
    ClearPullIn();
}





