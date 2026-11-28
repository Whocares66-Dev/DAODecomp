#include "EclipsePrivate/ReverbChannelGroup.h"

#include <intrin.h>

#include "ECBase/ECDynArray.h"

extern FMOD::System *g_fmodSystem;
extern float g_reverbDefaultFadeSeconds;

namespace EclipsePrivate
{

extern ECBase::ECDynArray<ReverbChannelGroup *> g_reverbChannelGroups;
extern ReverbChannelGroup *g_nullReverbChannelGroup;

static __forceinline ReverbChannelGroup *&ReverbGroupAt(unsigned int index)
{
    if (index < g_reverbChannelGroups.InlineSize())
        return g_reverbChannelGroups.CheckedAt(index);
    return g_nullReverbChannelGroup;
}

// FUNCTION: 0x005BE1C0
ECBase::ECString ReverbChannelGroup::GetName()
{
    return name;
}

// FUNCTION: 0x005BF9B0
ReverbChannelGroup::ReverbChannelGroup() : unk198(0.0f)
{
    FMOD_REVERB_PROPERTIES off = FMOD_PRESET_OFF;
    dsp = 0;
    group = 0;
    propsA0 = off;
    fadeSeconds = 0.33f;
    props24 = off;
    props11C = off;
}

// FUNCTION: 0x005BFAE0
ReverbChannelGroup::~ReverbChannelGroup()
{
    if (dsp != 0)
    {
        dsp->setBypass(true);
    }
}

// FUNCTION: 0x005BFB40
bool ReverbChannelGroup::CreateGroupAndDSP(const char *name, int id, ReverbChannelGroup *parent, bool createDSP)
{
    unk1A0 = id;
    if (parent == 0)
    {
        if (!createDSP)
        {
            FMOD::ChannelGroup *master;
            int r = g_fmodSystem->getMasterChannelGroup(&master);
            if (r == 0)
            {
                group = master;
                return true;
            }
            return false;
        }
    }
    int r = g_fmodSystem->createChannelGroup(name, &group);
    if (r != 0)
        return false;
    if (createDSP)
    {
        // createChannelGroup succeeded, so r is zero.
        FMOD::DSP **pdsp = &dsp + r;
        r = g_fmodSystem->createDSPByType(FMOD_DSP_TYPE_SFXREVERB, pdsp);
        if (r != 0)
            return false;
        group->addDSP(dsp, (FMOD::DSPConnection **)r);
        dsp->setBypass(true);
    }
    if (parent != 0)
    {
        FMOD::ChannelGroup *p = parent->group;
        if (p != 0)
        {
            p->addGroup(group);
        }
        else
        {
            return false;
        }
    }
    return true;
}

// FUNCTION: 0x005BFC00
void ReverbChannelGroup::BlendInt(int target, int start, int *out)
{
    float s = (float)start;
    s = s + ((float)target - s) * (1.0f - unk198);
    *out = (int)s;
}

// FUNCTION: 0x005BFC40
void ReverbChannelGroup::BlendFloat(float target, float start, float *out)
{
    *out = (1.0f - unk198) * (target - start) + start;
}

// FUNCTION: 0x005BFC70
bool ReverbChannelGroup::ApplyToDSP(FMOD_REVERB_PROPERTIES *props, float dryLevel)
{
    int count;
    if (dsp == 0)
        return false;
    if (dsp->getNumParameters(&count) != FMOD_OK)
        return false;
    for (int i = 0; i < count; ++i)
    {
        switch (i)
        {
        case FMOD_DSP_SFXREVERB_DRYLEVEL:
            dsp->setParameter(i, dryLevel);
            break;
        case FMOD_DSP_SFXREVERB_ROOM:
            dsp->setParameter(i, (float)props->Room);
            break;
        case FMOD_DSP_SFXREVERB_ROOMHF:
            dsp->setParameter(i, (float)props->RoomHF);
            break;
        case FMOD_DSP_SFXREVERB_ROOMROLLOFFFACTOR:
            dsp->setParameter(i, props->RoomRolloffFactor);
            break;
        case FMOD_DSP_SFXREVERB_DECAYTIME:
            dsp->setParameter(i, props->DecayTime);
            break;
        case FMOD_DSP_SFXREVERB_DECAYHFRATIO:
            dsp->setParameter(i, props->DecayHFRatio);
            break;
        case FMOD_DSP_SFXREVERB_REFLECTIONSLEVEL:
            dsp->setParameter(i, (float)props->Reflections);
            break;
        case FMOD_DSP_SFXREVERB_REFLECTIONSDELAY:
            dsp->setParameter(i, props->ReflectionsDelay);
            break;
        case FMOD_DSP_SFXREVERB_REVERBLEVEL:
            dsp->setParameter(i, (float)props->Reverb);
            break;
        case FMOD_DSP_SFXREVERB_REVERBDELAY:
            dsp->setParameter(i, props->ReverbDelay);
            break;
        case FMOD_DSP_SFXREVERB_DIFFUSION:
            dsp->setParameter(i, props->Diffusion);
            break;
        case FMOD_DSP_SFXREVERB_DENSITY:
            dsp->setParameter(i, props->Density);
            break;
        case FMOD_DSP_SFXREVERB_HFREFERENCE:
            dsp->setParameter(i, props->HFReference);
            break;
        case FMOD_DSP_SFXREVERB_ROOMLF:
            dsp->setParameter(i, (float)props->RoomLF);
            break;
        case FMOD_DSP_SFXREVERB_LFREFERENCE:
            dsp->setParameter(i, props->LFReference);
            break;
        default:
            break;
        }
    }
    return true;
}

} // namespace EclipsePrivate

// FUNCTION: 0x005C18C0
bool __cdecl FindReverbChannelGroupIndex(const ECBase::ECString &name, unsigned int *index)
{
    using namespace EclipsePrivate;
    unsigned int count = g_reverbChannelGroups.InlineSize();
    unsigned int i = 0;
    while (i < count)
    {
        if (ReverbGroupAt(i)->GetName().operator==(name))
        {
            *index = i;
            return true;
        }
        ++i;
    }
    return false;
}

// FUNCTION: 0x005C1A40
void *__cdecl GetReverbChannelGroup(unsigned int index)
{
    using namespace EclipsePrivate;
    if (index < g_reverbChannelGroups.InlineSize())
    {
        ReverbChannelGroup **entry = &g_reverbChannelGroups.CheckedAt(index);
        _ReadWriteBarrier();
        return *entry;
    }
    return 0;
}

// FUNCTION: 0x005C30A0
bool SetReverbChannelGroupPreset(int index, const ECBase::ECString &name, float unused, float time)
{
    using namespace EclipsePrivate;
    if (index < (int)g_reverbChannelGroups.InlineSize() && index > 0)
    {
        ReverbChannelGroup *group = ReverbGroupAt(index);
        if (group)
        {
            float fade = g_reverbDefaultFadeSeconds;
            if (time >= 0.0f)
                fade = time;
            return group->ReverbChannelGroup_SetPreset(name, fade, 0.0f);
        }
    }
    return false;
}

// From src/Audio/0x005C23E0_ReverbChannelGroup_SetPreset.cpp
#ifndef WIN32
#define WIN32
#endif
#include <fmod_event.hpp>
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
// Preserve the original temporary cleanup without the STL destructor reset
// stores.
struct Utf8Temporary
{
    char storage[sizeof(ECBase::PoolCharString)];
    __forceinline ECBase::PoolCharString &value()
    {
        return *(ECBase::PoolCharString *)storage;
    }
    __forceinline Utf8Temporary(ECBase::ECString *source) throw()
    {
        new (storage) ECBase::PoolCharString(source->ToNarrow());
    }
    __forceinline ~Utf8Temporary()
    {
        if (value().capacity() >= 16)
            ::operator delete((void *)value().c_str());
    }
};
struct ReverbPresetName : ECBase::ECString
{
    ECBase::ECString &FUN_004C2AB0(const ECBase::ECString &right);
};
extern FMOD::EventSystem *g_fmodEventSystem;
class ReverbChannelGroup
{
  public:
    int pad0[2];
    ReverbPresetName name;
    FMOD_REVERB_PROPERTIES presetA, presetB, presetC;
    float fadeTime198;
    int pad19C;
    int mode1A0;
    bool SetPreset(ECBase::ECString *nameWString, float fadeGate, float unused);
};
// FUNCTION: 0x005C23E0
bool ReverbChannelGroup::SetPreset(ECBase::ECString *nameWString, float fadeGate, float unused)
{
    FMOD::EventSystem *fmod = g_fmodEventSystem;
    if (!fmod)
        return false;
    FMOD_REVERB_PROPERTIES p = FMOD_PRESET_OFF;
    if (!nameWString->empty())
    {
        if (*nameWString == L"force_generic")
        {
            FMOD_REVERB_PROPERTIES g = FMOD_PRESET_GENERIC;
            p = g;
        }
        else
        {
            Utf8Temporary holder(nameWString);
            ECBase::PoolCharString &tmp = holder.value();
            fmod->getReverbPreset(tmp.c_str(), &p, 0);
        }
    }
    name.FUN_004C2AB0(*nameWString);
    int m = mode1A0;
    if (m > 0)
    {
        if (m > 3)
            return false;
        fadeTime198 = 1.0f;
        p.Instance = m - 1;
        presetA = p;
        int result;
        if (fadeGate == 0.0f)
        {
            presetB = p;
            presetC = p;
            result = fmod->setReverbProperties(&p);
        }
        else
        {
            presetB = presetC;
            result = 0;
        }
        return result == 0;
    }
    return false;
}

// From src/Audio/0x005BE210_FMODFileHandle_FMODFileHandle.cpp
// Candidate for 0x005BE210 FMODFileHandle::FMODFileHandle.

namespace Multithreading
{
class Semaphore
{
  public:
    Semaphore(int initial, int maximum);
    ~Semaphore();
};
} // namespace Multithreading

class Stub
{
  public:
    Stub();
    ~Stub();
};

class FMODFileHandle
{
  public:
    FMODFileHandle();
    int unk0;
    Stub unk4;
    char pad5[0xb];
    Multithreading::Semaphore sem10;
};

// FUNCTION: 0x005BE210
FMODFileHandle::FMODFileHandle() : sem10(1, 1)
{
}
