#pragma once
#include "ECBase/ECString.h"
#include "EclipsePrivate/CContentRenderer.h"
#include <string>
#include <vector>
#include <stddef.h>
namespace EclipsePrivate { class CContent; }
namespace FMOD { class Event; }
namespace ECBase { template <class T> class ECDynArray; }
class Settings;
namespace EclipsePrivate
{
class CContentBank;
class CMusicThemeContent_FMOD;
struct CategoryData;
} // namespace EclipsePrivate
namespace FMOD
{
class EventCategory;
class EventProject;
} // namespace FMOD

namespace EclipsePrivate
{
CContentRenderer *CreateContentRenderer_FMOD(); // 0x005BDD40

class CContentRenderer_FMOD : public EclipsePrivate::CContentRenderer
{
  public:
    virtual ~CContentRenderer_FMOD(); // override slot 0, 0x005C5430 (scalar
                                      // deleting destructor at 0x005C5A40)
    virtual bool Init(Settings *settings, bool flag,
                      void *extra);                          // override slot 1, 0x005C54B0
    virtual bool GetInitFlag();                              // override slot 2, 0x005BE530
    virtual void Update(float dt);                           // override slot 3, 0x005C19A0
    virtual void Pause();                                    // override slot 4, 0x005C1BC0
    virtual void Resume();                                   // override slot 5, 0x005C1BF0
    virtual void SetListenerPosition(const float *position); // override slot 6, 0x005BE790
    virtual void SetListenerOrientation(const float *forward,
                                        const float *up);                       // override slot 7, 0x005BE7F0
    virtual EclipsePrivate::CContentBank *CreateContentBank();                  // override slot 9, 0x005BE4B0
    virtual EclipsePrivate::CContent *CreateContent();                                              // override slot 10, 0x005C0260
    virtual EclipsePrivate::CMusicThemeContent_FMOD *CreateMusicThemeContent(); // override slot 11, 0x005C4910
    virtual bool SetCategory(const ECBase::ECString &name, const float *gain, const float *volume,
                             const float *pitch); // override slot 12, 0x005C3A80
    virtual bool SetCategoryPaused(const ECBase::ECString &categoryName,
                                   bool paused); // override slot 13, 0x005C1A70
    virtual bool SetReverb(const ECBase::ECString *nameWString, float unused,
                           float time);         // override slot 14, 0x005C35F0
    virtual void SetReverbPresets(ECBase::ECDynArray<ECBase::ECString> *names); // override slot 15, 0x005C37F0
    virtual bool GetProjectEventNames(ECBase::ECString *projectName,
                                      std::vector<ECBase::ECString> *out);                          // override slot 16, 0x005C4260
    virtual bool GetReverbPresetNames(std::vector<ECBase::ECString> *out); // override slot 17, 0x005C45C0
    virtual bool GetCPUUsage(float *dsp, float *stream, float *update,
                             float *total);                  // override slot 18, 0x005BE740
    virtual void GetMemoryStats(int *current, int *maximum); // override slot 19, 0x005BE780
    virtual bool GetWaveBankDebugText(ECBase::ECString *outText,
                                      bool streamsOnly);                  // override slot 20, 0x005C0310
    virtual bool GetReverbDebugText(ECBase::ECString *out);                           // override slot 21, 0x005C17A0
    virtual void GetCategoryDebugText(ECBase::ECString *out);                         // override slot 22, 0x005C3130
    virtual bool StopEvent(FMOD::Event *event);                                  // override slot 23, 0x005BE650
    virtual void *GetOutputHandle();                                      // override slot 24, 0x005BE630
    virtual bool GetSpeakerModeName(ECBase::ECString *outName);           // override slot 25, 0x005BE540
    EclipsePrivate::CategoryData *AddCategory(FMOD::EventCategory *node); // 0x005C4980
    CContentRenderer_FMOD();                                              // 0x005BE410
    bool LoadAudioCategories();                                           // 0x005C5280
    void Shutdown();                                                      // 0x005C53E0

    static unsigned long s_initThreadId; // 0x00C32514

    int speakerMode;                           // +0x40
    FMOD::EventProject *categoryProject; // +0x44
    ECBase::ECString names[3];           // +0x48
    bool unk9C;                          // +0x9C
};
} // namespace EclipsePrivate
typedef char EclipsePrivate__CContentRenderer_FMOD_off_unk40
    [offsetof(EclipsePrivate::CContentRenderer_FMOD, speakerMode) == 0x40 ? 1 : -1];
typedef char EclipsePrivate__CContentRenderer_FMOD_off_categoryProject
    [offsetof(EclipsePrivate::CContentRenderer_FMOD, categoryProject) == 0x44 ? 1 : -1];
typedef char EclipsePrivate__CContentRenderer_FMOD_off_names
    [offsetof(EclipsePrivate::CContentRenderer_FMOD, names) == 0x48 ? 1 : -1];
typedef char EclipsePrivate__CContentRenderer_FMOD_off_unk9C
    [offsetof(EclipsePrivate::CContentRenderer_FMOD, unk9C) == 0x9C ? 1 : -1];
