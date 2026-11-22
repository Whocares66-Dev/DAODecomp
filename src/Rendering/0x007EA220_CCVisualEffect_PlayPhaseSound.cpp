// Candidate for 0x007EA220 CCVisualEffect::PlayPhaseSound. Check: python tools/daocheck.py <this file>
#include <xmmintrin.h>
// VisualEffectCache.h defines the base itself. Supply the nonvirtual lookup
// declaration from TwoDimArrayCache.h at the base destructor declaration.
#define TwoDimArrayCache() TwoDimArrayCache(); void* GetEntry(volatile unsigned int key)
#include "VisualEffectCache.h"  // verified class header (tools/adopt.py)
#undef TwoDimArrayCache
#include "SoundPlayParams.h"  // verified class header (tools/adopt.py)

class SoundEventInstance {
public:
    SoundEventInstance();
    ~SoundEventInstance();
    bool Stop(unsigned char immediate);
    void SetVolume(float db);
    void SetPitchOffset(float pitch);
    void Set3DPosition(void* position);
    bool Start(int startArg, bool cutsceneScale);
    bool Resolve(const void* name, bool loadProject, bool precache, int mode);
    char pad0[0xc8];
};

class ECMemory {
public:
    static void operator_delete(void* p);
};

// SoundPlayParams exposes an opaque string. Reserve the rest of its
// 0x1c-byte engine storage when constructing parameters on the stack.
struct PhaseSoundParams : SoundPlayParams {
    char stringStorage[0x30 - sizeof(SoundPlayParams)];
};

class SoundManager {
public:
    static SoundManager* Get();
    bool PlayOneShot(const void* path, void* pos, bool loadProject, SoundPlayParams* params);
};

class CClientExoApp {
public:
    int GetGameMode();
};

extern CClientExoApp* g_clientExoApp;

extern VisualEffectCache g_visualEffectCache;

class AnimBase {
public:
    void* GetPosition(void* outPosition);
};

class IAnimSource {
public:
    virtual void s00();
    virtual void s04();
    virtual void s08();
    virtual void s0C();
    virtual void s10();
    virtual void s14();
    virtual void s18();
    virtual void s1C();
    virtual void s20();
    virtual void s24();
    virtual void s28();
    virtual void s2C();
    virtual void s30();
    virtual void s34();
    virtual void s38();
    virtual void s3C();
    virtual void s40();
    virtual void s44();
    virtual void s48();
    virtual void s4C();
    virtual void s50();
    virtual void s54();
    virtual void s58();
    virtual void s5C();
    virtual AnimBase* GetAnimation();
};

class CCVisualEffect {
public:
    virtual void vf00();
    char pad0[0x120 - 4];
    float pos120;
    float pos124;
    float pos128;
    char pad1[0x440 - 0x12c];
    unsigned char crustBound;
    int phase;
    int placement;
    int row;
    unsigned int owner;
    unsigned int crustTarget;
    SoundEventInstance* durationSound;
    const void* GetImpactSoundName();
    float GetImpactSoundVolume();
    float GetImpactSoundPitch();
    const void* GetDurationSoundName();
    float GetDurationSoundVolume();
    float GetDurationSoundPitch();
    const void* GetCessationSoundName();
    float GetCessationSoundVolume();
    float GetCessationSoundPitch();
    void PlayPhaseSound(int phase);
};

// FUNCTION: 0x007EA220
void CCVisualEffect::PlayPhaseSound(int phase)
{
    bool is9 = g_clientExoApp->GetGameMode() == 9;
    if (phase == this->phase) {
        return;
    }
    if (is9) {
        return;
    }
    if (durationSound != 0) {
        durationSound->Stop(0);
    }

    struct { int data[7]; } tmp;
    __declspec(align(16)) float pos[4];
    pos[0] = pos120;
    pos[1] = pos124;
    pos[2] = pos128;
    IAnimSource* holder = (IAnimSource*)((char*)this + 0x70);
    AnimBase* anim = holder->GetAnimation();
    if (anim != 0 && pos[0] == 0.0f && pos[1] == 0.0f) {

        void* p = anim->GetPosition(&tmp);
        *(__m128*)pos = *(__m128*)p;
    }
    switch (phase) {
    case 2:
        {
            unsigned int key = row;
            char* e = (char*)g_visualEffectCache.GetEntry(key) + 0x6c;
            if (*(int*)(e + 0x14) == 0) {
                return;
            }
            PhaseSoundParams params;
            params.volume = GetImpactSoundVolume();
            params.pitch = GetImpactSoundPitch();
            params.unk0 = 3;
            SoundManager::Get()->PlayOneShot(GetImpactSoundName(), pos, false, &params);
        }
        break;
    case 3:
        if (durationSound == 0) {
            durationSound = new SoundEventInstance();
            if (durationSound->Resolve(GetDurationSoundName(), false, false, 0)) {
                durationSound->SetVolume(GetDurationSoundVolume());
                durationSound->SetPitchOffset(GetDurationSoundPitch());
            } else {
                SoundEventInstance* snd = durationSound;
                if (snd != 0) {
                    snd->~SoundEventInstance();
                    ECMemory::operator_delete(snd);
                    durationSound = 0;
                }
            }
        }
        if (durationSound != 0) {
            durationSound->Set3DPosition(pos);
            durationSound->Start(0, false);
        }
        break;
    case 4:
        {
            unsigned int key = row;
            char* e = (char*)g_visualEffectCache.GetEntry(key) + 0x90;
            if (*(int*)(e + 0x14) == 0) {
                return;
            }
            PhaseSoundParams params;
            params.volume = GetCessationSoundVolume();
            params.pitch = GetCessationSoundPitch();
            params.unk0 = 3;
            SoundManager::Get()->PlayOneShot(GetCessationSoundName(), pos, false, &params);
        }
        break;
    }
}







