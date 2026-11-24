#include "ECBase/ECString.h"


class MusicController {
public:
    char pad0[0x80];
    float volume;
    float optionsVolume;
    void SetVolume(float volume);
};

extern const wchar_t* g_voiceCategoryNames[4];

class Audio {
public:
 float VolumeSliderToDecibels(float);
 float DecibelsToGain(float);
};

struct SoundOptions;
class SoundManager {
public:
    char pad0[0x64];
    unsigned char soundOff;
    unsigned char voiceOff;
    unsigned char musicOff;
    unsigned char field_0x67;
    float soundSlider;
    float voiceSlider;
    float musicSlider;
    char pad1[0x120 - 0x74];
    MusicController* music;

    bool SetCategory(const ECBase::ECString& name, float* gain, float* volume, float* pitch);
    void StopByPath(const ECBase::ECString& path);
    void ApplyVolumeOptions(const SoundOptions* options);
};

struct SoundOptions {
    unsigned char soundOff;
    unsigned char voiceOff;
    unsigned char musicOff;
    unsigned char field_0x67;
    float soundSlider;
    float voiceSlider;
    float musicSlider;
};

// FUNCTION: 0x005BC2F0
void SoundManager::ApplyVolumeOptions(const SoundOptions* options)
{
    const wchar_t** p;
    const SoundOptions* pvVar3 = options;
    float gain;
    MusicController* pMVar1;
    if (voiceSlider != pvVar3->voiceSlider || voiceOff != pvVar3->voiceOff) {
        gain = ((Audio*)this)->VolumeSliderToDecibels(pvVar3->voiceSlider);
        if (pvVar3->voiceOff != 0) {
            gain = -60.0f;
        }
        gain = ((Audio*)this)->DecibelsToGain(gain);
        p = g_voiceCategoryNames;
        do {
            SetCategory(*p, 0, &gain, 0);
        } while ((int)(++p) < (int)(g_voiceCategoryNames + 4));
        SetCategory(ECBase::ECString(L"CRambient_ss"), 0, &gain, 0);
        SetCategory(ECBase::ECString(L"hespith_duck"), 0, &gain, 0);
    }
    if (soundSlider != pvVar3->soundSlider || soundOff != pvVar3->soundOff) {
        gain = ((Audio*)this)->VolumeSliderToDecibels(pvVar3->soundSlider);
        if (pvVar3->soundOff != 0) {
            gain = -60.0f;
        }
        gain = ((Audio*)this)->DecibelsToGain(gain);
        SetCategory(ECBase::ECString(L"footsteps"), 0, &gain, 0);
        SetCategory(ECBase::ECString(L"movement"), 0, &gain, 0);
        SetCategory(ECBase::ECString(L"gui"), 0, &gain, 0);
        SetCategory(ECBase::ECString(L"combat"), 0, &gain, 0);
        SetCategory(ECBase::ECString(L"vfx"), 0, &gain, 0);
        SetCategory(ECBase::ECString(L"placeables"), 0, &gain, 0);
        SetCategory(ECBase::ECString(L"ambient"), 0, &gain, 0);
        SetCategory(ECBase::ECString(L"vfxambient"), 0, &gain, 0);
        SetCategory(ECBase::ECString(L"unducked"), 0, &gain, 0);
        SetCategory(ECBase::ECString(L"cutscene"), 0, &gain, 0);
        SetCategory(ECBase::ECString(L"amb_oneshots"), 0, &gain, 0);
        SetCategory(ECBase::ECString(L"dog_main"), 0, &gain, 0);
    }
    if ((musicSlider != pvVar3->musicSlider || musicOff != pvVar3->musicOff) && (pMVar1 = music) != 0) {
        gain = ((Audio*)this)->VolumeSliderToDecibels(pvVar3->musicSlider);
        if (pvVar3->musicOff != 0) {
            gain = -60.0f;
        }
        pMVar1->optionsVolume = ((Audio*)this)->DecibelsToGain(gain);
        music->SetVolume(music->volume);
        if (gain <= -60.0) {
            {StopByPath(L"audio_categories/ducking/OnCombatMusic"); }
            {StopByPath(L"audio_categories/ducking/OnExploreMusic"); }
        }
    }
    *(SoundOptions*)&soundOff = *pvVar3;
}

