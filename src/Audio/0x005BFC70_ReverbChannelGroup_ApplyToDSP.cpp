#include <windows.h>
#ifndef WIN32
#define WIN32
#endif
#include <fmod.hpp>
#include <fmod_dsp.h>

class ReverbChannelGroup {
public:
    char pad0[4];
    FMOD::DSP* dsp;

    bool ApplyToDSP(FMOD_REVERB_PROPERTIES* props, float dryLevel);
};

// FUNCTION: 0x005BFC70
bool ReverbChannelGroup::ApplyToDSP(FMOD_REVERB_PROPERTIES* props, float dryLevel)
{
    int count;
    if (dsp == 0)
        return false;
    if (dsp->getNumParameters(&count) != FMOD_OK)
        return false;
    for (int i = 0; i < count; ++i) {
        switch (i) {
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
