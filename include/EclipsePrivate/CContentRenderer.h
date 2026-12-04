#pragma once

#include <xmmintrin.h>
#include <vector>
#include <string>
#include "Math/Vector4f.h"

namespace ECBase
{
class ECString;
}
class Settings;

namespace EclipsePrivate
{
class CContentBank;
class CMusicThemeContent_FMOD;
class CContentRenderer
{
  public:
    CContentRenderer()
    {
        listenerPosition.x = 0;
        listenerPosition.y = 0;
        listenerPosition.z = 0;
        listenerForward.x = 0;
        listenerForward.y = 0;
        listenerForward.z = 0;
        listenerUp.x = 0;
        listenerUp.y = 0;
        listenerUp.z = 0;
    }
    virtual ~CContentRenderer(); // slot 0, 0x005BDEF0
    virtual bool Init(Settings *settings, bool flag,
                      void *extra); // slot 1, 0x005C54B0 (CContentRenderer_FMOD::Init, matched)
    virtual bool GetInitFlag();     /* new slot 2, not yet matched, named after
                                       EclipsePrivate::CContentRenderer_FMOD::GetInitFlag */
    virtual void Update(float dt);  /* new slot 3, not yet matched, named after
                                       EclipsePrivate::CContentRenderer_FMOD::Update */
    virtual void Pause();           /* new slot 4, not yet matched, named after
                                       EclipsePrivate::CContentRenderer_FMOD::Pause */
    virtual void Resume();          /* new slot 5, not yet matched, named after
                                       EclipsePrivate::CContentRenderer_FMOD::Resume */
    virtual void SetListenerPosition(const float *position); // new slot 6, matched, 0x005BDD00
    virtual void SetListenerOrientation(const float *forward,
                                        const float *up); // new slot 7, matched, 0x005BDD20
    virtual void vf20(int a, int b);                      /* new slot 8: two stack arguments (ret 8), does nothing */
    virtual EclipsePrivate::CContentBank *
    CreateContentBank();           /* new slot 9, not yet matched, named after
                                      EclipsePrivate::CContentRenderer_FMOD::CreateContentBank
                                    */
    virtual void *CreateContent(); /* new slot 10, not yet matched, named after
                                      EclipsePrivate::CContentRenderer_FMOD::CreateContent */
    virtual EclipsePrivate::CMusicThemeContent_FMOD *
    CreateMusicThemeContent(); /* new slot 11, not yet matched, named after
                                  EclipsePrivate::CContentRenderer_FMOD::CreateMusicThemeContent
                                */
    virtual bool SetCategory(const ECBase::ECString &name, const float *gain, const float *volume,
                             const float *pitch); // slot 12, 0x005C3A80 (matched)
    // SoundManager::SetCategoryPaused 0x005B7540 passes its own category name
    // straight through
    virtual bool SetCategoryPaused(const ECBase::ECString &categoryName,
                                   bool paused); // slot 13 (CContentRenderer_FMOD 0x005C1A70)
    virtual bool SetReverb(void *nameWString, float unused,
                           float time);         /* new slot 14, not yet matched, named after
                                                   EclipsePrivate::CContentRenderer_FMOD::SetReverb */
    virtual void SetReverbPresets(void *names); /* new slot 15, not yet matched, named after
                                                   EclipsePrivate::CContentRenderer_FMOD::SetReverbPresets */
    virtual bool GetProjectEventNames(void *projectName,
                                      void *out); // slot 16, 0x005C4260: two stack arguments (ret 8), result in
                                                  // al; the argument types are not read
    virtual bool GetReverbPresetNames(
        std::vector<ECBase::ECString> *out); /* new slot 17, not yet matched, named after
                                                EclipsePrivate::CContentRenderer_FMOD::GetReverbPresetNames
                                              */
    virtual bool GetCPUUsage(float *dsp, float *stream, float *update,
                             float *total);                 /* new slot 18, not yet matched, named after
                                                               EclipsePrivate::CContentRenderer_FMOD::GetCPUUsage */
    virtual int GetMemoryStats(int *current, int *maximum); /* new slot 19, not yet matched, named after
                                        EclipsePrivate::CContentRenderer_FMOD::GetMemoryStats */
    virtual bool GetWaveBankDebugText(ECBase::ECString *outText,
                                      bool streamsOnly); // slot 20, 0x005C0310 (matched)
    virtual bool GetReverbDebugText(void *out);          /* new slot 21, not yet matched, named after
                                                            EclipsePrivate::CContentRenderer_FMOD::GetReverbDebugText */
    virtual void GetCategoryDebugText(void *out);        /* new slot 22, not yet matched, named after
                                                            EclipsePrivate::CContentRenderer_FMOD::GetCategoryDebugText
                                                          */
    virtual bool StopEvent(void *event);                 /* new slot 23, not yet matched, named after
                                                            EclipsePrivate::CContentRenderer_FMOD::StopEvent */
    virtual void *GetOutputHandle();                     /* new slot 24, not yet matched, named after
                                                            EclipsePrivate::CContentRenderer_FMOD::GetOutputHandle
                                                          */
    virtual bool GetSpeakerModeName(
        ECBase::ECString *outName);  /* new slot 25, not yet matched, named after
                                        EclipsePrivate::CContentRenderer_FMOD::GetSpeakerModeName
                                      */
    Math::Vector4f listenerPosition; // +0x10 own, 1 files; also: float f10 (base-of-matched,
                                     // 2 files), Vec3 pos (used, 2 files); overlapped by
                                     // weaker: float f14 +0x14, float f18 +0x18
    Math::Vector4f listenerForward;  // +0x20 own, 1 files; also: float f20
                                     // (base-of-matched, 2 files); overlapped by
                                     // weaker: float f24 +0x24, float f28 +0x28
    Math::Vector4f listenerUp;       // +0x30 own, 1 files; also: float f30
                                     // (base-of-matched, 2 files); overlapped by
                                     // weaker: float f34 +0x34, float f38 +0x38
};
} // namespace EclipsePrivate
