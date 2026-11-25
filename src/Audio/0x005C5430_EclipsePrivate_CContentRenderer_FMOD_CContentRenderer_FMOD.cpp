#include <windows.h>
#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)

namespace EclipsePrivate {
class CContentRenderer_FMOD : public CContentRenderer {
public:
    virtual ~CContentRenderer_FMOD();
    virtual bool Init(Settings* settings, bool flag, void* extra);
    virtual bool GetInitFlag();
    virtual void Update(float dt);
    virtual void Pause();
    virtual void Resume();
    virtual void SetListenerPosition(const float* position);
    virtual void SetListenerOrientation(const float* forward, const float* up);
    virtual EclipsePrivate::CContentBank* CreateContentBank();
    virtual void* CreateContent();
    virtual EclipsePrivate::CMusicThemeContent_FMOD* CreateMusicThemeContent();
    virtual bool SetCategory(const ECBase::ECString& name, const float* gain, const float* volume, const float* pitch);
    virtual bool SetCategoryPaused(const ECBase::ECString& categoryName, bool paused);
    virtual bool SetReverb(void* nameWString, float unused, float time);
    virtual void SetReverbPresets(void* names);
    virtual bool GetProjectEventNames(void* projectName, void* out);
    virtual bool GetReverbPresetNames(std::vector<std::wstring>* out);
    virtual bool GetCPUUsage(float* dsp, float* stream, float* update, float* total);
    virtual int GetMemoryStats();
    virtual bool GetWaveBankDebugText(ECBase::ECString* outText, bool streamsOnly);
    virtual bool GetReverbDebugText(void* out);
    virtual void GetCategoryDebugText(void* out);
    virtual bool StopEvent(void* event);
    virtual void* GetOutputHandle();
    virtual bool GetSpeakerModeName(ECBase::ECString* outName);
    void Shutdown();
private:
    int pad40[2];
    std::wstring names[3];
};
}

// FUNCTION: 0x005C5430
EclipsePrivate::CContentRenderer_FMOD::~CContentRenderer_FMOD()
{
    Shutdown();
}


