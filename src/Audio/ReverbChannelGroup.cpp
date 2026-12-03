#include "EclipsePrivate/ReverbChannelGroup.h"

#include <intrin.h>
#include <fmod_event.hpp>

#include "ECBase/ECDynArray.h"
#include "FMODFileHandle.h"

extern FMOD::System *g_fmodSystem;
extern FMOD::EventSystem *g_fmodEventSystem;
extern const float g_reverbDefaultFadeSeconds = 0.33f;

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
ReverbChannelGroup::ReverbChannelGroup() : fadeRemaining(0.0f)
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
    reverbInstance = id;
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
    s = s + ((float)target - s) * (1.0f - fadeRemaining);
    *out = (int)s;
}

// FUNCTION: 0x005BFC40
void ReverbChannelGroup::BlendFloat(float target, float start, float *out)
{
    *out = (1.0f - fadeRemaining) * (target - start) + start;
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

// From src/Audio/0x005C09A0_ReverbChannelGroup_UpdateFade.cpp
// FUNCTION: 0x005C09A0
void ReverbChannelGroup::ReverbChannelGroup_UpdateFade(float dt)
{
    float zero = 0.0f;
    if (fadeRemaining > zero)
    {
        fadeRemaining = fadeRemaining - dt / fadeSeconds;
        BlendInt(props24.Room, propsA0.Room, &props11C.Room);
        if (dsp != 0)
        {
            if (props11C.Room > -10000)
                dsp->setBypass(false);
            else
                dsp->setBypass(true);
        }
        if (fadeRemaining > zero)
        {
            BlendFloat(props24.AirAbsorptionHF, propsA0.AirAbsorptionHF, &props11C.AirAbsorptionHF);
            BlendFloat(props24.DecayHFRatio, propsA0.DecayHFRatio, &props11C.DecayHFRatio);
            BlendFloat(props24.DecayLFRatio, propsA0.DecayLFRatio, &props11C.DecayLFRatio);
            BlendFloat(props24.DecayTime, propsA0.DecayTime, &props11C.DecayTime);
            BlendFloat(props24.Density, propsA0.Density, &props11C.Density);
            BlendFloat(props24.Diffusion, propsA0.Diffusion, &props11C.Diffusion);
            BlendFloat(props24.EchoDepth, propsA0.EchoDepth, &props11C.EchoDepth);
            BlendFloat(props24.EchoTime, propsA0.EchoTime, &props11C.EchoTime);
            BlendFloat(props24.EnvDiffusion, propsA0.EnvDiffusion, &props11C.EnvDiffusion);
            BlendInt(props24.Environment, propsA0.Environment, &props11C.Environment);
            BlendFloat(props24.EnvSize, propsA0.EnvSize, &props11C.EnvSize);
            BlendFloat(props24.HFReference, propsA0.HFReference, &props11C.HFReference);
            BlendFloat(props24.LFReference, propsA0.LFReference, &props11C.LFReference);
            BlendFloat(props24.ModulationDepth, propsA0.ModulationDepth, &props11C.ModulationDepth);
            BlendFloat(props24.ModulationTime, propsA0.ModulationTime, &props11C.ModulationTime);
            BlendInt(props24.Reflections, propsA0.Reflections, &props11C.Reflections);
            BlendFloat(props24.ReflectionsDelay, propsA0.ReflectionsDelay, &props11C.ReflectionsDelay);
            BlendInt(props24.Reverb, propsA0.Reverb, &props11C.Reverb);
            BlendFloat(props24.ReverbDelay, propsA0.ReverbDelay, &props11C.ReverbDelay);
            BlendInt(props24.RoomHF, propsA0.RoomHF, &props11C.RoomHF);
            BlendInt(props24.RoomLF, propsA0.RoomLF, &props11C.RoomLF);
            BlendFloat(props24.RoomRolloffFactor, propsA0.RoomRolloffFactor, &props11C.RoomRolloffFactor);
        }
        else
        {
            FMOD::DSP *old = dsp;
            fadeRemaining = 0.0f;
            props11C = props24;
            if (old != 0)
            {
                if (props24.Room <= -10000)
                    old->setBypass(true);
                else
                    old->setBypass(false);
            }
        }
        if (dsp != 0)
        {
            ApplyToDSP(&props11C, 0.0f);
            return;
        }
        FMOD::EventSystem *fs = g_fmodEventSystem;
        if (fs != 0)
        {
            props11C.Instance = reverbInstance - 1;
            fs->setReverbProperties(&props11C);
        }
    }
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
// FUNCTION: 0x005C23E0
bool EclipsePrivate::ReverbChannelGroup::ReverbChannelGroup_SetPreset(const ECBase::ECString &presetName,
                                                                      float fadeGate, float unused)
{
    ECBase::ECString *nameWString = const_cast<ECBase::ECString *>(&presetName);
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
    name = *nameWString;
    int m = reverbInstance;
    if (m > 0)
    {
        if (m > 3)
            return false;
        fadeRemaining = 1.0f;
        p.Instance = m - 1;
        props24 = p;
        int result;
        if (fadeGate == 0.0f)
        {
            propsA0 = p;
            props11C = p;
            result = fmod->setReverbProperties(&p);
        }
        else
        {
            propsA0 = props11C;
            result = 0;
        }
        return result == 0;
    }
    return false;
}

// The handle constructor calls the folded initializer for Resources. Its
// exception cleanup releases the resource if semaphore construction fails.
inline Resources::Resources()
{
    reinterpret_cast<ResourceSlot *>(this)->ResourceSlot::ResourceSlot();
}

inline Resources::~Resources()
{
    Release();
}

// FUNCTION: 0x005BE210
FMODFileHandle::FMODFileHandle() : sem10(1, 1)
{
}
