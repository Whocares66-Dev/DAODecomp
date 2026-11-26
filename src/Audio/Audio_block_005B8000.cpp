#include "WStringMap.h"
#include "ECBase/ECDynArray.h"
#include "SoundEventInstance.h"
#include "ECBase/ECString.h"

class SoundManager {
public:
    SoundManager();
    char pad0[0x2D0];

    static void* s_instance;
    static void* Get();
};

extern "C" void __cdecl _invalid_parameter_noinfo();

class SoundEmitter { public:
    void StopAllInstances();
    int pad0[7]; unsigned char registered, dirty; short unk1E;
    ECBase::ECDynArray<SoundEventInstance*> instances;
};

class MusicThemeWrapper;

class MusicController {
public:
    char pad0[0x54];
    int lastMode;
    MusicThemeWrapper* theme;
    char pad1[0x94 - 0x5c];
    unsigned char endOfGameCredits;
    unsigned char creditsUseChargenTrack;

    bool SetTheme(void* name, bool oneShot);
    void StartCreditsMusic();
};

class MusicThemeWrapper {
public:
    bool SetTrack(void* track, bool flag, bool force);
};

// The callees take the name's address: a literal passed straight to a const ECString& helper (AGENTS.md).
static __forceinline bool SetThemeNamed(MusicController* c, const ECBase::ECString& name) { return c->SetTheme((void*)&name, false); }
static __forceinline bool SetTrackNamed(MusicController* c, const ECBase::ECString& name) { return c->theme->SetTrack((void*)&name, false, false); }

// From src/Audio/0x005B8060_WStringMap_Find.cpp
// FUNCTION: 0x005B8060
template<class T>
T WStringMap<T>::FindValue(const ECBase::ECString& key)
{
    FindResult r = Find(key);
    if (!r.found) {
        return 0;
    }
    return r.it->second;
}

template void* WStringMap<void*>::FindValue(const ECBase::ECString& key);

// From src/Audio/0x005B9020_SoundManager_Get.cpp
// FUNCTION: 0x005B9020
void* SoundManager::Get()
{
    if (s_instance == 0) {
        s_instance = new SoundManager();
    }
    return s_instance;
}

// From src/Audio/0x005B95C0_SoundEmitter_StopAllInstances.cpp
// FUNCTION: 0x005B95C0
void SoundEmitter::StopAllInstances() {
    unsigned count = instances.size();
    for (unsigned i = 0; i < count; ++i) {
        SoundEventInstance* inst = (*instances.GetOrDefault(i));
        if (inst) inst->Stop(0);
    }
    dirty = 0;
}

// From src/Audio/0x005BBA20_MusicController_StartCreditsMusic.cpp
// FUNCTION: 0x005BBA20
void MusicController::StartCreditsMusic()
{
    if (endOfGameCredits != 0) {
        SetThemeNamed(this, L"music/_EndOfGameCredits");
    }
    else {
        if (theme == 0) return;
        if (creditsUseChargenTrack != 0) {
            SetTrackNamed(this, L"chargen");
        }
        else {
            SetTrackNamed(this, L"credits_df");
        }
    }
}
