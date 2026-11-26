#include "CameraRig.h"
#include "CClientExoApp.h"
#include "Quaternion.h"
#include <math.h>
#include <xmmintrin.h>

class CameraBehaviour {
public:
    char pad0[0x88];
    float unk88;
};

class World {
public:
    bool IsRayClear(void* from, void* to, unsigned mask, float radius);
};
extern CClientExoApp* g_clientExoApp;

typedef Math::Vector4f Vec4f;

__forceinline float Length(__m128 v, Vec4f& t) {
    *(__m128*)&t = v;
    return sqrtf(t.x * t.x + t.y * t.y + t.z * t.z);
}
const float DAT_00B107FC = 9.999999974752427e-07f;

__forceinline void ScaleYZ(float* dst, const float* src, float s) {
    dst[0] = src[0] * s;
    dst[1] = s * src[1];
}

// From src/Camera/0x006C2BF0_CameraRig_SetZoom.cpp
// FUNCTION: 0x006C2BF0
void CameraRig::SetZoom(float value)
{
    CameraBehaviour* behaviour = (CameraBehaviour *)(FindBehaviour(2, 0));
    if (behaviour != 0) {
        behaviour->unk88 = value;
        return;
    }
    zoom = value;
}

// From src/Camera/0x006C32C0_CameraRig_ApplyPullInHit.cpp
// FUNCTION: 0x006C32C0
void CameraRig::ApplyPullInHit(const Math::Vector4f* hitPosition, float dt)
{
    static float s_pullInRate = 15.0f;
    __declspec(align(16)) struct { Vec4f delta, offset, direction, centre; } vectors;
    __m128 diff = _mm_sub_ps(*(const __m128*)hitPosition, *(__m128*)&rawPosition);
    float wantedDistance = Length(diff, vectors.delta);

    GetOrbitCentre(&vectors.centre);
    *(__m128*)&vectors.offset = _mm_sub_ps(*(__m128*)&vectors.centre, *(__m128*)&rawPosition);
    float maxDistance = (0.0 < Length(*(__m128*)&vectors.offset, vectors.delta) - 0.25)
        ? Length(*(__m128*)&vectors.offset, vectors.delta) - 0.25 : 0.0;
    wantedDistance = wantedDistance < maxDistance ? wantedDistance : maxDistance;

    GetOrbitDirection(&vectors.direction);

    vectors.delta.x = vectors.direction.x * wantedDistance;
    ScaleYZ(&vectors.delta.y, &vectors.direction.y, wantedDistance);
    *(__m128*)&vectors.delta = _mm_sub_ps(_mm_add_ps(*(__m128*)&vectors.delta, *(__m128*)&rawPosition), *(__m128*)&finalPosition);
    float distanceSquared = vectors.delta.x * vectors.delta.x + vectors.delta.y * vectors.delta.y + vectors.delta.z * vectors.delta.z;
    if (distanceSquared > DAT_00B107FC) {
        Vector3::Normalized((Vector3*)&vectors.offset, (Vector3*)&vectors.delta);
        orientation.GetYAxis((float*)&vectors.delta);
        volatile float dot = (volatile float&)vectors.delta.y * vectors.offset.y + vectors.offset.x * vectors.delta.x + (volatile float&)vectors.delta.z * vectors.offset.z;
        if (dot < 0.0f) {
            return;
        }
    }
    if (fabs(wantedDistance - pullIn) > DAT_00B107FC && pullIn < wantedDistance) {
        volatile float step = s_pullInRate * dt;
        double nextDistance = pullIn + step;
        float limitedDistance = (nextDistance < wantedDistance) ? nextDistance : wantedDistance;
        pullIn = limitedDistance;

        const float factor = pullIn;
        vectors.offset.x = factor * vectors.direction.x;
        ScaleYZ(&vectors.offset.y, &vectors.direction.y, factor);
        *(__m128*)&vectors.offset = _mm_add_ps(*(__m128*)&vectors.offset, *(__m128*)&rawPosition);
        World* world = (World *)(g_clientExoApp->field10C);
        if (world == 0 ||
            world->IsRayClear(&vectors.offset, &vectors.centre, 0x1024, 0.0f)) {
            pullInReleaseSpeed = 0.0f;
            return;
        }
    }
    pullIn = wantedDistance;
    pullInReleaseSpeed = 0.0f;
}
