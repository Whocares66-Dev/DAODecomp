#include <windows.h>
#ifndef WIN32
#define WIN32
#endif
#include <fmod_event.hpp>
#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)

extern FMOD::System* g_fmodSystem;
extern FMOD::EventSystem* g_fmodEventSystem;

namespace EclipsePrivate {
class __declspec(novtable) InitializedRenderer : public CContentRenderer {
protected:
    InitializedRenderer() {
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
};

class CContentRenderer_FMOD : public InitializedRenderer {
public:
    CContentRenderer_FMOD();
    virtual ~CContentRenderer_FMOD();
    virtual bool Init(Settings* settings, bool flag, void* extra);
    virtual bool GetInitFlag();
    virtual void Update(float dt);
    virtual void Pause();
    virtual void Resume();
    virtual void SetListenerPosition(const float* position);
    virtual void SetListenerOrientation(const float* forward, const float* up);
    virtual void vf20();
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
private:
    int unk40;
    int unk44;
    std::wstring names[3];
    char unk9C;
};
}

#pragma optimize("p", on)
// FUNCTION: 0x005BE410
EclipsePrivate::CContentRenderer_FMOD::CContentRenderer_FMOD()
{
    int zero = 0;
    g_fmodSystem = (FMOD::System*)zero;
    g_fmodEventSystem = (FMOD::EventSystem*)zero;
    unk44 = zero;
    unk9C = (char)zero;
    unk40 = -1;
}



