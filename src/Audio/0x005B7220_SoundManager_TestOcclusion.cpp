#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include <xmmintrin.h>
#include <stdlib.h>
#include "EclipsePrivate/CContentRenderer.h" // verified class header (tools/adopt.py)
#include "Math/Vector3.h"

struct Vec3
{
    float x, y, z;
};

__declspec(align(16))

class SoundEventInstance
{
  public:
    char pad0[0x10];
    float maxDist; // +0x10
    char pad1[0x18 - 0x14];
    int type;              // +0x18
    unsigned char flags1c; // +0x1c
    char pad2[0x24 - 0x1d];
    float occValue; // +0x24
    float occDist;  // +0x28
    char pad3[0xbd - 0x2c];
    unsigned char flagBD; // +0xbd
    char pad4[0xc1 - 0xbe];
    unsigned char smoothing; // +0xc1

    void GetPosition(float *out);
    void GetOcclusion(float *a, float *b);
    bool GetInfo(float *a, void *b, void *c);
    void SmoothOcclusion(float dt);
};

class SoundOcclusionCache
{
  public:
    char pad0[0x1a0];
    unsigned char Query(float *from, float *to, float *outValue, int *outFlag);
};

class SoundManager
{
  public:
    char pad0[0x55];
    unsigned char occlusionEnabled; // +0x55
    char pad1[0x5c - 0x56];
    int gameMode; // +0x5c
    char pad2[0x90 - 0x60];
    EclipsePrivate::CContentRenderer *renderer; // +0x90
    char pad3[0x130 - 0x94];
    SoundOcclusionCache occlusionCache; // +0x130

    Vec3 *GetListenerPosition(Vec3 *out);
    void TestOcclusion(SoundEventInstance *instance, bool atStart);
};

// FUNCTION: 0x005B7220
void SoundManager::TestOcclusion(SoundEventInstance *instance, bool atStart)
{
    static int s_testPercent = 100;
    Vector3 a;
    Vector3 b;
    Vector3 c;
    float dist;
    float occ;
    float info;

    if (occlusionEnabled == 0)
        return;
    if (instance->flagBD == 0)
        return;
    if (gameMode == 0xc)
        return;
    if (instance->type != 1)
        return;
    if (atStart)
    {
        instance->GetPosition(&a.x);
        Vector3 *v;
        if (instance->flags1c & 1)
        {
            dist = Vector3::Magnitude(a);
        }
        else
        {
            GetListenerPosition((Vec3 *)&b);
            *(__m128 *)&b = _mm_sub_ps(*(__m128 *)&a, *(__m128 *)&b);
            dist = Vector3::Magnitude(b);
        }

        if (dist > instance->maxDist * 1.25)
            return;
    }
    instance->GetOcclusion(&occ, &dist);
    if (instance->GetInfo(&info, 0, 0))
    {
        if (!(info > 0.0f) && occ != 1.0f && !atStart)
        {
            instance->smoothing = 1;
            return;
        }
        EclipsePrivate::CContentRenderer *r = renderer;
        Math::Vector4f *p = &r->listenerPosition;
        a.x = p->x;
        a.y = p->y;
        a.z = p->z;
        instance->GetPosition(&b.x);
        __m128 right = *(__m128 *)&a;
        _ReadWriteBarrier();
        __m128 left = *(__m128 *)&b;
        _ReadWriteBarrier();
        *(__m128 *)&c = _mm_sub_ps(left, right);
        if (Vector3::Magnitude(c) > 0.05f)
        {
            if (rand() % 100 > s_testPercent)
                return;
            occlusionCache.Query(&b.x, &a.x, &occ, (int *)&dist);
        }
        else
        {
            occ = 0.0f;
            dist = 0.0f;
        }
        instance->occValue = occ;
        instance->occDist = dist;
        if (instance->smoothing != 0)
        {
            instance->SmoothOcclusion(-1.0f);
            instance->smoothing = 0;
        }
    }
}
