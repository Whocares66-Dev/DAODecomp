#include "SoundPlayParams.h"  // verified class header (tools/adopt.py)
#include <map>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

class SoundEventInstance {
public:
    unsigned char UpdateDucks(float dt);
    bool Stop(unsigned char immediate);
    bool Start(int startArg, bool cutsceneScale);
};

struct DuckEntry {
    SoundEventInstance* inst;
    int count;
};

class MusicController {
public:
    void UpdateDucks();
};

typedef std::map<ECBase::ECString, void*> DuckMap;
struct DuckIter {
    DuckMap::const_iterator pos;
    bool valid;
};
template<class T> class WStringMap {
public:
    DuckMap map;
    ECBase::ECString defaultKey;
    T defaultValue;
    __forceinline bool Begin(DuckIter* it) {
        if (map.empty()) return false;
        it->pos = map.begin();
        it->valid = true;
        return true;
    }
    __forceinline const T& GetFoundValue(DuckIter* it) {
        return it->valid ? it->pos->second : defaultValue;
    }
    __forceinline bool Next(DuckIter* it) {
        if (!it->valid) return false;
        ++it->pos;
        if (it->pos == map.end()) return false;
        return it->valid;
    }
};

class SoundManager {
public:
    char pad0[0x5c];
    int gameMode;
    int previousGameMode;
    char pad1[0xa8 - 0x64];
    ECBase::ECDynArray<SoundEventInstance*> liveInstances;
    char pad2[0xf4 - 0xb8];
    WStringMap<void*> categoryDuckingEvents;
    MusicController* music;

    bool PlayOneShot(const ECBase::ECString& path, void* pos, bool loadProject, SoundPlayParams* params);
    bool SetCategory(void* name, float* gain, float* volume, float* pitch);
    void StopByPath(const ECBase::ECString& path);
    void UpdateDucking(float dt);
};

// FUNCTION: 0x005BD220
void SoundManager::UpdateDucking(float dt)
{
    if (previousGameMode != gameMode) {
        switch (gameMode) {
        default: break;
        case 4:
            if (previousGameMode != 5) PlayOneShot(L"audio_categories/ducking/OnCutscene", 0, false, 0);
            break;
        case 5:
            if (previousGameMode != 4) PlayOneShot(L"audio_categories/ducking/OnCutscene", 0, false, 0);
            break;
        case 2:
            PlayOneShot(L"audio_categories/ducking/OnDeath", 0, false, 0);
            break;
        case 9:
            PlayOneShot(L"audio_categories/ducking/OnGameLoading", 0, false, 0);
            break;
        }
        switch (previousGameMode) {
        case 4:
            if (gameMode != 5) StopByPath(L"audio_categories/ducking/OnCutscene");
            break;
        case 5:
            if (gameMode != 4) StopByPath(L"audio_categories/ducking/OnCutscene");
            break;
        case 2:
            StopByPath(L"audio_categories/ducking/OnDeath");
            break;
        case 9:
            StopByPath(L"audio_categories/ducking/OnGameLoading");
            break;
        }
    }
    if (music) {
        music->UpdateDucks();
    }
    DuckIter it;
    if (categoryDuckingEvents.Begin(&it)) {
        do {
            DuckEntry* e = (DuckEntry*)categoryDuckingEvents.GetFoundValue(&it);
            if (e->count > 0) e->inst->Start(0, false);
            else e->inst->Stop(0);
        } while (categoryDuckingEvents.Next(&it));
    }
    ECBase::ECString empty(L"");
    float gain = 1.0f;
    float pitch = 0.0f;
    SetCategory(&empty, &gain, 0, &pitch);
    unsigned int n = liveInstances.size();
    for (unsigned int i = 0; i < n; i++) {
        SoundEventInstance** p = liveInstances.GetOrDefault(i);
        if (*p) (*p)->UpdateDucks(dt);
    }
}
