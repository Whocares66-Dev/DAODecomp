#pragma once

#include <xmmintrin.h>
#include <vector>
#include <string>
#include "Math/Vector4f.h"
#include "Pathfinding/Vector4f.h"
namespace EclipsePrivate
{
class CContent;
}
namespace FMOD
{
class Event;
}
namespace ECBase
{
template <class T> class ECDynArray;
}

namespace ECBase
{
class ECString;
}
struct SoundSettings;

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
    virtual bool Init(SoundSettings *settings, bool loadMusicProject,
                      void *outputData); // slot 1, 0x005C54B0 (CContentRenderer_FMOD::Init, matched)
    virtual bool GetInitFlag();          /* new slot 2, not yet matched, named after
                                            EclipsePrivate::CContentRenderer_FMOD::GetInitFlag */
    virtual void Update(float dt);       /* new slot 3, not yet matched, named after
                                            EclipsePrivate::CContentRenderer_FMOD::Update */
    virtual void Pause();                /* new slot 4, not yet matched, named after
                                            EclipsePrivate::CContentRenderer_FMOD::Pause */
    virtual void Resume();               /* new slot 5, not yet matched, named after
                                            EclipsePrivate::CContentRenderer_FMOD::Resume */
    virtual void SetListenerPosition(const Math::Vector4f *position); // new slot 6, matched, 0x005BDD00
    virtual void SetListenerOrientation(const Math::Vector4f *forward,
                                        const Math::Vector4f *up); // new slot 7, matched, 0x005BDD20
    virtual void vf20(int a, int b); /* new slot 8: two stack arguments (ret 8), does nothing */
    virtual EclipsePrivate::CContentBank *
    CreateContentBank();                               /* new slot 9, not yet matched, named after
                                                          EclipsePrivate::CContentRenderer_FMOD::CreateContentBank
                                                        */
    virtual EclipsePrivate::CContent *CreateContent(); /* new slot 10, not yet matched, named after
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
    virtual bool SetReverb(const ECBase::ECString *nameWString, float unused,
                           float time); /* new slot 14, not yet matched, named after
                                           EclipsePrivate::CContentRenderer_FMOD::SetReverb */
    virtual void SetReverbPresets(ECBase::ECDynArray<ECBase::ECString> *names); /* new slot 15, not yet matched, named
                                                   after EclipsePrivate::CContentRenderer_FMOD::SetReverbPresets */
    virtual bool GetProjectEventNames(
        const ECBase::ECString *projectName,
        std::vector<ECBase::ECString> *out); // slot 16, 0x005C4260: two stack arguments (ret 8), result in
                                             // al; the argument types are not read
    virtual bool GetReverbPresetNames(
        std::vector<ECBase::ECString> *out); /* new slot 17, not yet matched, named after
                                                EclipsePrivate::CContentRenderer_FMOD::GetReverbPresetNames
                                              */
    virtual bool GetCPUUsage(float *dsp, float *stream, float *update,
                             float *total);                  /* new slot 18, not yet matched, named after
                                                                EclipsePrivate::CContentRenderer_FMOD::GetCPUUsage */
    virtual void GetMemoryStats(int *current, int *maximum); /* new slot 19, 0x00738C90 (Stub::NoOp_8), named after
                                        EclipsePrivate::CContentRenderer_FMOD::GetMemoryStats */
    virtual bool GetWaveBankDebugText(ECBase::ECString *outText,
                                      bool streamsOnly);      // slot 20, 0x005C0310 (matched)
    virtual bool GetReverbDebugText(ECBase::ECString *out);   /* new slot 21, not yet matched, named after
                                                     EclipsePrivate::CContentRenderer_FMOD::GetReverbDebugText */
    virtual void GetCategoryDebugText(ECBase::ECString *out); /* new slot 22, not yet matched, named after
                                                     EclipsePrivate::CContentRenderer_FMOD::GetCategoryDebugText
                                                   */
    virtual bool StopEvent(FMOD::Event *event);               /* new slot 23, not yet matched, named after
                                                          EclipsePrivate::CContentRenderer_FMOD::StopEvent */
    virtual void *GetOutputHandle();                          /* new slot 24, not yet matched, named after
                                                                 EclipsePrivate::CContentRenderer_FMOD::GetOutputHandle
                                                               */
    virtual bool GetSpeakerModeName(
        ECBase::ECString *outName);         /* new slot 25, not yet matched, named after
                                               EclipsePrivate::CContentRenderer_FMOD::GetSpeakerModeName
                                             */
    Pathfinding::Vector4f listenerPosition; // +0x10
    Pathfinding::Vector4f listenerForward;  // +0x20
    Pathfinding::Vector4f listenerUp;       // +0x30
};
} // namespace EclipsePrivate
