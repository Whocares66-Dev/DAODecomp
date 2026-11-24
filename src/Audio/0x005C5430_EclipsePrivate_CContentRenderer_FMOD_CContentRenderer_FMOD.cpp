#include <windows.h>
#include "EclipsePrivate/CContentRenderer.h"  // verified class header (tools/adopt.py)

namespace EclipsePrivate {
class CContentRenderer_FMOD : public CContentRenderer {
public:
    virtual ~CContentRenderer_FMOD();
    virtual /*?*/ void Init(/* signature not read: see the disassembly */);
    virtual bool GetInitFlag();
    virtual void Update(float dt);
    virtual void Pause();
    virtual void Resume();
    virtual void SetListenerPosition(const float* position);
    virtual void SetListenerOrientation(const float* forward, const float* up);
    virtual EclipsePrivate::CContentBank* CreateContentBank();
    virtual void* CreateContent();
    virtual EclipsePrivate::CMusicThemeContent_FMOD* CreateMusicThemeContent();
    virtual /*?*/ void SetCategory(/* signature not read: see the disassembly */);
    virtual bool SetCategoryPaused(const ECBase::ECString& categoryName, bool paused);
    virtual bool SetReverb(void* nameWString, float unused, float time);
    virtual void SetReverbPresets(void* names);
    virtual /*?*/ void GetProjectEventNames(/* signature not read: see the disassembly */);
    virtual bool GetReverbPresetNames(std::vector<std::wstring>* out);
    virtual bool GetCPUUsage(float* dsp, float* stream, float* update, float* total);
    virtual int GetMemoryStats();
    virtual /*?*/ void GetWaveBankDebugText(/* signature not read: see the disassembly */);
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


