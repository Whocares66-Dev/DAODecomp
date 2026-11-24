#pragma optimize("", off)
#define __forceinline __declspec(noinline)
#include "ECBase/ECString.h"
#undef __forceinline
#pragma optimize("", on)
#include "EclipsePrivate/CContentRenderer.h"
#include "SoundDuck.h"
#include "ECBase/ECDynArray.h"


namespace std {
// The engine's pointer vectors return a shared default slot for an absent index.
}

// Preserve the string local's stack protection without changing its size.
struct SoundCategoryName : ECBase::ECString {
    wchar_t protection[0];
    __forceinline SoundCategoryName() {}
    __forceinline ~SoundCategoryName() {}
    __forceinline ECBase::ECString& value() { return *(ECBase::ECString*)this; }
};

struct ParameterInfo {
    const char* name;
    float value, rangeMin, rangeMax, seekSpeed, velocity;
};

class SoundEmitter {
public:
    void FlushTransformToInstances();
};

class SoundEventInstance {
public:
    unsigned unk0, unk4;
    float timeSinceStart, timeAudible;
    char pad10[0x10];
    int timeParamIndex;
    char pad24[0x10];
    float distanceScale;
    char pad38[0x40];
    ECBase::ECDynArray<SoundDuck*> ducks;
    ECBase::ECDynArray<ECBase::ECString> pauseCategories;
    char pad98[0xbe - 0x98];
    bool ownedByManager;
    char padBF[2];
    bool occlusionSnap;

    void SmoothOcclusion(float dt);
    bool ApplyMaxDistanceScale();
    bool SetParameter(const ECBase::ECString& name, float value, int arg);
    bool IsPlaying(int arg);
    void OnStop();
    bool GetParameterInfoByIndex(int index, ParameterInfo* out);
    bool Stop(unsigned char immediate);
    bool GetCategoryName(ECBase::ECString* out);
    bool ApplyVolumeAndPitch();
    ~SoundEventInstance();
};

class MusicController {
public:
    void Update(float dt);
};

class SoundOcclusionCache {
public:
    void Invalidate();
};

class SoundManager {
public:
    char pad0[0x54];
    bool initialised;
    char pad55[3];
    int ambientVoicesPlaying;
    int gameMode, previousGameMode;
    char pad64[0x2c];
    EclipsePrivate::CContentRenderer* renderer;
    char pad94[0x14];
    ECBase::ECDynArray<SoundEventInstance*> liveInstances;
    char padB8[0x2c];
    ECBase::ECDynArray<SoundEmitter*> emitters;
    char padF4[0x2c];
    MusicController* musicController;
    char pad124[0xc];
    SoundOcclusionCache occlusionCache;

    void Update(int mode, float dt);
    void UpdateDucking(float dt);
    void TestOcclusion(SoundEventInstance* instance, bool atStart);
    void UpdatePlaybackLimits();
};

__forceinline void AddTime(float& elapsed, float dt) {
    elapsed += dt;
}

// FUNCTION: 0x005BD880
void SoundManager::Update(int mode, float dt) {
    previousGameMode = gameMode;
    gameMode = mode;

    if (renderer) {
        UpdateDucking(dt);
        occlusionCache.Invalidate();
        ambientVoicesPlaying = 0;

        for (unsigned i = 0; i < liveInstances.size(); ++i) {
            SoundEventInstance* inst = liveInstances[i];
            if (!inst)
                continue;

            inst->SmoothOcclusion(dt);
            if (inst->timeSinceStart >= 0.0f)
                AddTime(inst->timeSinceStart, dt);

            if (gameMode != 4 && gameMode != 5 && inst->distanceScale != 1.0f) {
                inst->distanceScale = 1.0f;
                inst->ApplyMaxDistanceScale();
                inst->SetParameter(L"cutscene", 0.0f, 0);
            }

            if (!inst->IsPlaying(1)) {
                inst->occlusionSnap = true;
                if (inst->timeSinceStart >= 0.0f && (inst->unk4 > 0 || inst->unk0 > 0))
                    inst->OnStop();

                if (inst->ownedByManager &&
                    ((inst->timeAudible >= 0.0f && inst->timeSinceStart >= 0.0f) ||
                     (inst->timeAudible < 0.0f && inst->timeSinceStart >= 2.0f))) {
                    bool keep = false;
                    ParameterInfo info;
                    if (inst->timeParamIndex >= 0 &&
                        inst->GetParameterInfoByIndex(inst->timeParamIndex, &info) &&
                        inst->timeSinceStart < info.rangeMax)
                        keep = true;

                    unsigned count = inst->ducks.size();
                    for (unsigned j = 0; j < count; ++j) {
                        if (inst->ducks[j]->state != 4) {
                            keep = true;
                            break;
                        }
                    }

                    if (inst->pauseCategories.empty() && !keep) {
                        delete inst;
                        --i;
                    }
                }
            } else {
                ParameterInfo info;
                if (inst->ownedByManager && inst->timeParamIndex >= 0 &&
                    inst->GetParameterInfoByIndex(inst->timeParamIndex, &info) &&
                    inst->timeSinceStart >= info.rangeMax + 3.0)
                    inst->Stop(0);

                SoundCategoryName category;
                inst->GetCategoryName(&category.value());
                if (category.value() == L"VOambient" || category.value() == L"VOambient_ss" ||
                    category.value() == L"CRambient_ss")
                    ++ambientVoicesPlaying;

                if (inst->timeAudible < 0.0f)
                    inst->timeAudible = dt;
                else
                    AddTime(inst->timeAudible, dt);

                TestOcclusion(inst, false);
                inst->ApplyVolumeAndPitch();
            }
        }
    }

    if (initialised) {
        UpdatePlaybackLimits();
        unsigned count = emitters.size();
        for (unsigned i = 0; i < count; ++i) {
            SoundEmitter* emitter = emitters[i];
            if (emitter)
                emitter->FlushTransformToInstances();
        }
        musicController->Update(dt);
        renderer->Update(dt);
    }
}

