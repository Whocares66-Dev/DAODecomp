#ifndef WIN32
#define WIN32
#endif
#include "ECFileAccess/FileAccess.h" // verified class header (tools/adopt.py)
#include "Resources.h"               // verified class header (tools/adopt.py)
#include <fmod.hpp>
#include <windows.h>
#include <fmod_event.hpp>
#include <vector>
#include "ECBase/ECString.h"
#include "EclipsePrivate/ReverbChannelGroup.h"
#include "FMODFileHandle.h"

// From src/Audio/0x005BE2D0_FMODFileReadCallback.cpp
extern "C" void *memcpy(void *dst, const void *src, unsigned int count);

// FUNCTION: 0x005BE2D0
FMOD_RESULT F_CALLBACK FMODFileReadCallback(void *handle, void *buf, unsigned int count, unsigned int *read,
                                            void *userdata)
{
    FMODFileHandle *s = static_cast<FMODFileHandle *>(handle);
    if (s == 0)
        return FMOD_ERR_INVALID_PARAM;
    if (read != 0)
    {
        s->sem10.Wait(0xffffffff);
        unsigned int avail;
        if (s->pos < s->size0C)
            avail = s->size0C - s->pos;
        else
            avail = 0;
        if (s->file != 0)
        {
            unsigned int n = avail;
            if (count <= avail)
                n = count;
            *read = s->file->Read(buf, n, 1);
        }
        else
        {
            unsigned int n = count;
            if (count > avail)
                n = avail;
            *read = n;
            if (avail == 0)
            {
                s->sem10.Release(1);
                return FMOD_ERR_FILE_EOF;
            }
            memcpy(buf, (char *)s->resource.Data() + s->pos, n);
        }
        s->pos += *read;
        if (*read < count)
        {
            s->sem10.Release(1);
            return FMOD_ERR_FILE_EOF;
        }
        s->sem10.Release(1);
    }
    return FMOD_OK;
}

// From src/Audio/0x005BF2C0_GetChannelGroupPositionMs.cpp
#ifndef WIN32
#define WIN32
#endif

// FUNCTION: 0x005BF2C0
bool GetChannelGroupPositionMs(FMOD::ChannelGroup *group, unsigned int *positionMs)
{
    if (group == 0)
        return false;
    int numChannels;
    int numGroups;
    FMOD::Channel *channel;
    FMOD::ChannelGroup *sub;
    if (group->getNumChannels(&numChannels) != FMOD_OK)
        return false;
    for (int i = 0; i < numChannels; ++i)
    {
        if (group->getChannel(i, &channel) == FMOD_OK && channel != 0)
        {
            if (channel->getPosition(positionMs, FMOD_TIMEUNIT_MS) == FMOD_OK)
                return true;
        }
    }
    if (group->getNumGroups(&numGroups) == FMOD_OK)
    {
        for (int j = 0; j < numGroups; ++j)
        {
            if (group->getGroup(j, &sub) == FMOD_OK && sub != 0)
            {
                if (GetChannelGroupPositionMs(sub, positionMs))
                    return true;
            }
        }
    }
    return false;
}

// From src/Audio/0x005BF380_GetChannelGroupSoundLengthMs.cpp
#ifndef WIN32
#define WIN32
#endif

// FUNCTION: 0x005BF380
bool GetChannelGroupSoundLengthMs(FMOD::ChannelGroup *channelGroup, unsigned int *outLengthMs)
{
    if (channelGroup == 0)
        return false;
    FMOD::ChannelGroup *group;
    int numGroups;
    FMOD::Sound *sound;
    int numChannels;
    if (channelGroup->getNumChannels(&numChannels) != FMOD_OK)
        return false;
    for (int i = 0; i < numChannels; ++i)
    {
        FMOD::Channel *channel;
        if (channelGroup->getChannel(i, &channel) == FMOD_OK && channel != 0 &&
            channel->getPosition(outLengthMs, FMOD_TIMEUNIT_MS) == FMOD_OK)
        {

            if (channel->getCurrentSound(&sound) == FMOD_OK &&
                sound->getLength(outLengthMs, FMOD_TIMEUNIT_MS) == FMOD_OK)
                return true;
        }
    }
    if (channelGroup->getNumGroups(&numGroups) == FMOD_OK)
    {
        for (int j = 0; j < numGroups; ++j)
        {

            if (channelGroup->getGroup(j, &group) == FMOD_OK && group != 0 &&
                GetChannelGroupSoundLengthMs(group, outLengthMs))
                return true;
        }
    }
    return false;
}

// From src/Audio/0x005BF470_SetChannelGroupPositionMs.cpp
#ifndef WIN32
#define WIN32
#endif

// FUNCTION: 0x005BF470
bool SetChannelGroupPositionMs(FMOD::ChannelGroup *group, unsigned int positionMs)
{
    if (group == 0)
        return false;
    int numChannels;
    int numGroups;
    FMOD::Channel *channel;
    FMOD::ChannelGroup *sub;
    if (group->getNumChannels(&numChannels) != FMOD_OK)
        return false;
    for (int i = 0; i < numChannels; ++i)
    {
        if (group->getChannel(i, &channel) == FMOD_OK && channel != 0)
        {
            if (channel->setPosition(positionMs, FMOD_TIMEUNIT_MS) == FMOD_OK)
                return true;
        }
    }
    if (group->getNumGroups(&numGroups) == FMOD_OK)
    {
        for (int j = 0; j < numGroups; ++j)
        {
            if (group->getGroup(j, &sub) == FMOD_OK && sub != 0)
            {
                if (SetChannelGroupPositionMs(sub, positionMs))
                    return true;
            }
        }
    }
    return false;
}

// From src/Audio/0x005C02D0_FMODFileCloseCallback.cpp
// Candidate for 0x005C02D0 FMODFileCloseCallback.

// FUNCTION: 0x005C02D0
FMOD_RESULT F_CALLBACK FMODFileCloseCallback(void *handle, void *userData)
{
    FMODFileHandle *h = static_cast<FMODFileHandle *>(handle);
    if (h == 0)
    {
        return (FMOD_RESULT)(int)((char *)h + 0x25);
    }
    if (h->file != 0)
    {
        delete h->file;
    }
    else
    {
        h->resource.Release();
    }
    h->~FMODFileHandle();
    ::operator delete(h);
    return FMOD_OK;
}

// From src/Audio/0x005C4140_CreateReverbChannelGroup.cpp
// Candidate for 0x005C4140 CreateReverbChannelGroup.

namespace EclipsePrivate
{
extern ECBase::ECDynArray<ReverbChannelGroup *> g_reverbChannelGroups;
}

// FUNCTION: 0x005C4140
EclipsePrivate::ReverbChannelGroup *__cdecl CreateReverbChannelGroup(const ECBase::ECString &name, int index,
                                                                     EclipsePrivate::ReverbChannelGroup *parent,
                                                                     bool withDsp)
{
    EclipsePrivate::ReverbChannelGroup *group = new EclipsePrivate::ReverbChannelGroup();
    {
        EclipsePrivate::ReverbChannelGroup *entry = group;
        ECBase::PoolCharString s = const_cast<ECBase::ECString &>(name).ToNarrow();
        if (group->CreateGroupAndDSP(s.c_str(), index, parent, 0))
        {
            EclipsePrivate::g_reverbChannelGroups.push_back(entry);
            return group;
        }
        delete group;
        return 0;
    }
}

// From src/Audio/0x005B7220_SoundManager_TestOcclusion.cpp
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include <xmmintrin.h>
#include <stdlib.h>
#include "EclipsePrivate/CContentRenderer.h" // verified class header (tools/adopt.py)
#include "Math/Vector3.h"
#include "SoundManager.h"
#include "SoundEventInstance.h"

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
