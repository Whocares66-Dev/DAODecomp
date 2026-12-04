#ifndef WIN32
#define WIN32
#endif
#include "ECFileAccess/FileAccess.h"
#include "Resources.h"
#include <fmod.hpp>
#include <windows.h>
#include <fmod_event.hpp>
#include <vector>
#include "ECBase/ECString.h"
#include "EclipsePrivate/ReverbChannelGroup.h"
#include "FMODFileHandle.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdlib.h>
#include "EclipsePrivate/CContentRenderer.h"
#include "Math/Vector3.h"
#include "SoundManager.h"
#include "SoundEventInstance.h"

// From src/Audio/0x005BE2D0_FMODFileReadCallback.cpp
extern "C" void *memcpy(void *dst, const void *src, unsigned int count);

// From src/Audio/0x005BF2C0_GetChannelGroupPositionMs.cpp
#ifndef WIN32
#define WIN32
#endif

// From src/Audio/0x005BF380_GetChannelGroupSoundLengthMs.cpp
#ifndef WIN32
#define WIN32
#endif

// From src/Audio/0x005BF470_SetChannelGroupPositionMs.cpp
#ifndef WIN32
#define WIN32
#endif

// From src/Audio/0x005C02D0_FMODFileCloseCallback.cpp
// Candidate for 0x005C02D0 FMODFileCloseCallback.

// From src/Audio/0x005C4140_CreateReverbChannelGroup.cpp
// Candidate for 0x005C4140 CreateReverbChannelGroup.

namespace EclipsePrivate
{
extern ECBase::ECDynArray<ReverbChannelGroup *> g_reverbChannelGroups;
}

// From src/Audio/0x005B7220_SoundManager_TestOcclusion.cpp
#pragma intrinsic(_ReadWriteBarrier)

// FUNCTION: 0x005B7220
void SoundManager::TestOcclusion(SoundEventInstance *instance, bool atStart)
{
    static int s_testPercent = 100;
    Math::Vector4f a;
    Math::Vector4f b;
    Math::Vector4f c;
    float dist;
    float occ;
    float info;

    if (occlusionEnabled == 0)
        return;
    if (instance->occludable == 0)
        return;
    if (gameMode == 0xc)
        return;
    if (instance->is3D != 1)
        return;
    if (atStart)
    {
        instance->GetPosition(&a);
        if (instance->headRelative & 1)
        {
            dist = Vector3::Magnitude(reinterpret_cast<const Vector3 &>(a));
        }
        else
        {
            GetListenerPosition(&b);
            b.v = _mm_sub_ps(a.v, b.v);
            dist = Vector3::Magnitude(reinterpret_cast<const Vector3 &>(b));
        }

        if (dist > instance->maxDistance * 1.25)
            return;
    }
    instance->GetOcclusion(&occ, &dist);
    if (instance->GetInfo(&info, 0, 0))
    {
        if (!(info > 0.0f) && occ != 1.0f && !atStart)
        {
            instance->occlusionSnap = 1;
            return;
        }
        EclipsePrivate::CContentRenderer *r = renderer;
        Math::Vector4f *p = &r->listenerPosition;
        a.x = p->x;
        a.y = p->y;
        a.z = p->z;
        instance->GetPosition(&b);
        __m128 right = a.v;
        _ReadWriteBarrier();
        __m128 left = b.v;
        _ReadWriteBarrier();
        c.v = _mm_sub_ps(left, right);
        if (Vector3::Magnitude(reinterpret_cast<const Vector3 &>(c)) > 0.05f)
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
        instance->occlusionDirectWanted = occ;
        instance->occlusionReverbWanted = dist;
        if (instance->occlusionSnap != 0)
        {
            instance->SmoothOcclusion(-1.0f);
            instance->occlusionSnap = 0;
        }
    }
}
