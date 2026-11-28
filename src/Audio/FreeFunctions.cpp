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
int __stdcall FMODFileReadCallback(FMODFileHandle *s, void *buf, unsigned int count, unsigned int *read, int unused5)
{
    if (s == 0)
        return 0x25;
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
                return 0x16;
            }
            memcpy(buf, (char *)s->unk4.Data() + s->pos, n);
        }
        s->pos += *read;
        if (*read < count)
        {
            s->sem10.Release(1);
            return 0x16;
        }
        s->sem10.Release(1);
    }
    return 0;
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
int __stdcall FMODFileCloseCallback(FMODFileHandle *h, void *userData)
{
    if (h == 0)
    {
        return (int)((char *)h + 0x25);
    }
    if (h->file != 0)
    {
        delete h->file;
    }
    else
    {
        h->unk4.Release();
    }
    h->~FMODFileHandle();
    ::operator delete(h);
    return 0;
}

// From src/Audio/0x005C09A0_ReverbChannelGroup_UpdateFade.cpp
#ifndef WIN32
#define WIN32
#endif

struct ReverbProps;

extern FMOD::EventSystem *g_fmodEventSystem;

struct ReverbBlock31
{
    int v[31];
};

class ReverbChannelGroup
{
  public:
    int unk00;
    int unk04;
    int pad08[7];
    int unk24;
    int unk28;
    float unk2C;
    float unk30;
    int unk34;
    int unk38;
    int unk3C;
    float unk40;
    float unk44;
    float unk48;
    int unk4C;
    float unk50;
    int pad54[3];
    int unk60;
    float unk64;
    int pad68[3];
    float unk74;
    float unk78;
    float unk7C;
    float unk80;
    float unk84;
    float unk88;
    float unk8C;
    float unk90;
    float unk94;
    float unk98;
    int pad9C[2];
    int unkA4;
    float unkA8;
    float unkAC;
    int unkB0;
    int unkB4;
    int unkB8;
    float unkBC;
    float unkC0;
    float unkC4;
    int unkC8;
    float unkCC;
    int padD0[3];
    int unkDC;
    float unkE0;
    int padE4[3];
    float unkF0;
    float unkF4;
    float unkF8;
    float unkFC;
    float unk100;
    float unk104;
    float unk108;
    float unk10C;
    float unk110;
    float unk114;
    int pad118;
    int unk11C;
    int unk120;
    float unk124;
    float unk128;
    int unk12C;
    int unk130;
    int unk134;
    float unk138;
    float unk13C;
    float unk140;
    int unk144;
    float unk148;
    int pad14C[3];
    int unk158;
    float unk15C;
    int pad160[3];
    float unk16C;
    float unk170;
    float unk174;
    float unk178;
    float unk17C;
    float unk180;
    float unk184;
    float unk188;
    float unk18C;
    float unk190;
    int pad194;
    float unk198;
    float unk19C;
    int unk1A0;

    void BlendInt(int target, int start, int *out);
    void BlendFloat(float target, float start, float *out);
    bool ApplyToDSP(ReverbProps *props, float value);
    void UpdateFade(float dt);
};

// Callee bodies (stand-ins, defined earlier so the register use is tracked)
void ReverbChannelGroup::BlendInt(int target, int start, int *out)
{
    float s = (float)start;
    s = s + ((float)target - s) * (1.0f - unk198);
    *out = (int)s;
}

void ReverbChannelGroup::BlendFloat(float target, float start, float *out)
{
    *out = (1.0f - unk198) * (target - start) + start;
}

// FUNCTION: 0x005C09A0
void ReverbChannelGroup::UpdateFade(float dt)
{
    float zero = 0.0f;
    if (unk198 > zero)
    {
        unk198 = unk198 - dt / unk19C;
        BlendInt(unk34, unkB0, &unk12C);
        if (unk04 != 0)
        {
            if (unk12C > -10000)
                ((FMOD::DSP *)unk04)->setBypass(false);
            else
                ((FMOD::DSP *)unk04)->setBypass(true);
        }
        if (unk198 > zero)
        {
            BlendFloat(unk84, unk100, &unk17C);
            BlendFloat(unk44, unkC0, &unk13C);
            BlendFloat(unk48, unkC4, &unk140);
            BlendFloat(unk40, unkBC, &unk138);
            BlendFloat(unk98, unk114, &unk190);
            BlendFloat(unk94, unk110, &unk18C);
            BlendFloat(unk78, unkF4, &unk170);
            BlendFloat(unk74, unkF0, &unk16C);
            BlendFloat(unk30, unkAC, &unk128);
            BlendInt(unk28, unkA4, &unk120);
            BlendFloat(unk2C, unkA8, &unk124);
            BlendFloat(unk88, unk104, &unk180);
            BlendFloat(unk8C, unk108, &unk184);
            BlendFloat(unk80, unkFC, &unk178);
            BlendFloat(unk7C, unkF8, &unk174);
            BlendInt(unk4C, unkC8, &unk144);
            BlendFloat(unk50, unkCC, &unk148);
            BlendInt(unk60, unkDC, &unk158);
            BlendFloat(unk64, unkE0, &unk15C);
            BlendInt(unk38, unkB4, &unk130);
            BlendInt(unk3C, unkB8, &unk134);
            BlendFloat(unk90, unk10C, &unk188);
        }
        else
        {
            int old = unk04;
            unk198 = 0.0f;
            *(ReverbBlock31 *)&unk11C = *(ReverbBlock31 *)&unk24;
            if (old != 0)
            {
                if (unk34 <= -10000)
                    ((FMOD::DSP *)old)->setBypass(true);
                else
                    ((FMOD::DSP *)old)->setBypass(false);
            }
        }
        if (unk04 != 0)
        {
            ApplyToDSP((ReverbProps *)&unk11C, 0.0f);
            return;
        }
        FMOD::EventSystem *fs = g_fmodEventSystem;
        if (fs != 0)
        {
            unk11C = unk1A0 - 1;
            fs->setReverbProperties((FMOD_REVERB_PROPERTIES *)&unk11C);
        }
    }
}

// From src/Audio/0x005C4140_CreateReverbChannelGroup.cpp
// Candidate for 0x005C4140 CreateReverbChannelGroup.

namespace EclipsePrivate
{
extern std::vector<ReverbChannelGroup *> g_reverbChannelGroups;
}

// FUNCTION: 0x005C4140
EclipsePrivate::ReverbChannelGroup *__cdecl CreateReverbChannelGroup(ECBase::ECString *name, int index,
                                                                     EclipsePrivate::ReverbChannelGroup *parent,
                                                                     bool withDsp)
{
    EclipsePrivate::ReverbChannelGroup *group = new EclipsePrivate::ReverbChannelGroup();
    {
        EclipsePrivate::ReverbChannelGroup *entry = group;
        ECBase::PoolCharString s = name->ToNarrow();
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
