#include "EclipsePrivate/CContentRenderer.h"

// From
// src/Audio/0x005BDCE0_EclipsePrivate_CContentRenderer_CContentRenderer.cpp
// FUNCTION: 0x005BDCE0
EclipsePrivate::CContentRenderer::~CContentRenderer()
{
}

// From
// src/Audio/0x005BDD00_EclipsePrivate_CContentRenderer_SetListenerPosition.cpp
// FUNCTION: 0x005BDD00
void EclipsePrivate::CContentRenderer::SetListenerPosition(const float *position)
{
    __m128 v = _mm_load_ps(position);
    _mm_store_ps((float *)&this->listenerPosition, v);
}

// From
// src/Audio/0x005BDD20_EclipsePrivate_CContentRenderer_SetListenerOrientation.cpp
// FUNCTION: 0x005BDD20
void EclipsePrivate::CContentRenderer::SetListenerOrientation(const float *forward, const float *up)
{
    *(__m128 *)&this->listenerUp = *(const __m128 *)up;
    *(__m128 *)&this->listenerForward = *(const __m128 *)forward;
}

// From src/Audio/0x005C54B0_EclipsePrivate_CContentRenderer_FMOD_Init.cpp
#include <windows.h>
#include <string.h>
#ifndef WIN32
#define WIN32
#endif
#include <fmod.hpp>
#include <fmod_event.hpp>
#include "ECBase/ECString.h"
namespace ECLog
{
void __cdecl Log(void *, const wchar_t *, int, unsigned short, const wchar_t *, ...);
}
namespace EngineServices
{
int Get();
void *GetLog();
} // namespace EngineServices
#include "Stub.h"
void *F_CALLBACK FMODMemoryAllocCallback(unsigned int size, FMOD_MEMORY_TYPE type);
void *F_CALLBACK FMODMemoryReallocCallback(void *ptr, unsigned int size, FMOD_MEMORY_TYPE type);
void F_CALLBACK FMODMemoryFreeCallback(void *ptr, FMOD_MEMORY_TYPE type);
FMOD_RESULT F_CALLBACK FMODFileOpenCallback(const char *name, int unicode, unsigned int *filesize, void **handle,
                                            void **userdata);
FMOD_RESULT F_CALLBACK FMODFileCloseCallback(void *handle, void *userdata);
FMOD_RESULT F_CALLBACK FMODFileReadCallback(void *handle, void *buffer, unsigned int sizebytes, unsigned int *bytesread,
                                            void *userdata);
FMOD_RESULT F_CALLBACK FMODFileSeekCallback(void *handle, unsigned int pos, void *userdata);
extern FMOD::EventSystem *g_fmodEventSystem;
extern FMOD::System *g_fmodSystem;
extern bool g_fmodUp;
void *__cdecl CreateReverbChannelGroup(const ECBase::ECString &, int, void *, bool);
struct Settings
{
    char pad0[9];
    bool unk9;
    char padA[10];
    bool unk14, unk15;
    char pad16[2];
    int unk18, unk1C, unk20, unk24, unk28;
};
namespace EclipsePrivate
{
class CContentRenderer_FMOD
{
  public:
    virtual ~CContentRenderer_FMOD();
    virtual bool Init(Settings *, bool, void *);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual bool GetSpeakerModeName(ECBase::ECString *);
    char pad4[0x3c];
    int unk40;
    char pad44[0x58];
    bool unk9C;
    bool LoadAudioCategories();
    static DWORD s_initThreadId;
};
} // namespace EclipsePrivate
#define LOG(line, message)                                                                                             \
    if (!Stub::ReturnFalse() && EngineServices::Get())                                                                 \
    ECLog::Log(EngineServices::GetLog(), L"..\\FMOD\\FMODInterface.cpp", line, 0x15, message)
// FUNCTION: 0x005C54B0
bool EclipsePrivate::CContentRenderer_FMOD::Init(Settings *settings, bool flag, void *extra)
{
    void *output = extra;
    FMOD_Memory_Initialize(0, 0, FMODMemoryAllocCallback, FMODMemoryReallocCallback, FMODMemoryFreeCallback,
                           (FMOD_MEMORY_TYPE)0x100000);
    FMOD::EventSystem_Create(&g_fmodEventSystem);
    if (!g_fmodEventSystem)
    {
        LOG(0x1eb, L"Retrieving FMOD event system failure");
        return false;
    }
    g_fmodEventSystem->getSystemObject(&g_fmodSystem);
    if (!g_fmodSystem)
    {
        LOG(0x1f4, L"Retrieving FMOD interface failure");
        return false;
    }
    unsigned version;
    g_fmodEventSystem->getVersion(&version);
    if (version < 0x42401)
    {
        if (!Stub::ReturnFalse() && EngineServices::Get())
            ECLog::Log(EngineServices::GetLog(), L"..\\FMOD\\FMODInterface.cpp", 0x200, 0x15,
                       L"Error! You are using an old version of FMOD %08x. This "
                       L"program requires %08x\n",
                       version, 0x42401);
    }
    FMOD_CAPS caps;
    FMOD_SPEAKERMODE speaker = FMOD_SPEAKERMODE_STEREO;
    FMOD_RESULT result = g_fmodSystem->getDriverCaps(0, &caps, 0, 0, &speaker);
    if (settings->unk15)
        speaker = FMOD_SPEAKERMODE_STEREO;
    if (result == FMOD_OK)
    {
        if (speaker == FMOD_SPEAKERMODE_7POINT1 && settings->unk14)
            speaker = FMOD_SPEAKERMODE_5POINT1;
        if (g_fmodSystem->setSpeakerMode(speaker) == FMOD_OK)
            unk40 = speaker;
        ECBase::ECString name("Invalid");
        GetSpeakerModeName(&name);
        if (!Stub::ReturnFalse() && EngineServices::Get())
            ECLog::Log(EngineServices::GetLog(), L"..\\FMOD\\FMODInterface.cpp", 0x222, 0x15, L"Speaker mode: %ls",
                       name.c_str());
        if (caps & FMOD_CAPS_HARDWARE_EMULATED)
        {
            g_fmodSystem->setDSPBufferSize(0x400, 10);
            LOG(0x228, L"Sound hardware emulated! There can be some latency issues!");
        }
    }
    char driver[256];
    if (g_fmodSystem->getDriverInfo(0, driver, 256, 0) == FMOD_OK)
    {
        if (strstr(driver, "SigmaTel"))
            g_fmodSystem->setSoftwareFormat(48000, FMOD_SOUND_FORMAT_PCMFLOAT, 0, 0, FMOD_DSP_RESAMPLER_LINEAR);
        else if (settings->unk9)
            g_fmodSystem->setSoftwareFormat(48000, FMOD_SOUND_FORMAT_PCM16, 0, 0, FMOD_DSP_RESAMPLER_CUBIC);
    }
    g_fmodSystem->setSoftwareChannels(settings->unk18);
    g_fmodEventSystem->setPluginPath(0);
    if (settings->unk20 >= 0x2000)
        g_fmodSystem->setStreamBufferSize(settings->unk20, FMOD_TIMEUNIT_RAWBYTES);
    FMOD_ADVANCEDSETTINGS advanced;
    memset(&advanced, 0, sizeof(advanced));
    advanced.cbsize = sizeof(advanced);
    advanced.maxADPCMcodecs = settings->unk24;
    advanced.maxMPEGcodecs = settings->unk28;
    advanced.eventqueuesize = 0x400;
    advanced.defaultDecodeBufferSize = 0xc80;
    g_fmodSystem->setAdvancedSettings(&advanced);
    if (g_fmodSystem->setOutput(FMOD_OUTPUTTYPE_DSOUND) != FMOD_OK)
        output = 0;
    result = g_fmodEventSystem->init(settings->unk1C, FMOD_INIT_SOFTWARE_OCCLUSION | FMOD_INIT_VOL0_BECOMES_VIRTUAL,
                                     output, FMOD_EVENT_INIT_NORMAL);
    if (result == FMOD_ERR_OUTPUT_ALLOCATED)
    {
        g_fmodSystem->setSoftwareFormat(48000, FMOD_SOUND_FORMAT_PCM16, 0, 0, FMOD_DSP_RESAMPLER_LINEAR);
        result = g_fmodEventSystem->init(settings->unk1C, FMOD_INIT_SOFTWARE_OCCLUSION, output, FMOD_EVENT_INIT_NORMAL);
        if (result == FMOD_ERR_OUTPUT_ALLOCATED)
        {
            g_fmodSystem->setSpeakerMode(FMOD_SPEAKERMODE_STEREO);
            unk40 = FMOD_SPEAKERMODE_STEREO;
            result =
                g_fmodEventSystem->init(settings->unk1C, FMOD_INIT_SOFTWARE_OCCLUSION, output, FMOD_EVENT_INIT_NORMAL);
        }
    }
    if (result == FMOD_OK)
    {
        void *a = CreateReverbChannelGroup(L"0_master", 0, 0, false);
        if (a)
        {
            void *b = CreateReverbChannelGroup(L"1_masterDSP", 1, a, true);
            if (b)
                for (int i = 0; i < 2; ++i)
                {
                    ECBase::ECString name;
                    ECBase::ECString::Format(&name, L"%d_slaveDSP", i);
                    CreateReverbChannelGroup(name, i + 2, b, true);
                }
        }
        g_fmodUp = true;
    }
    g_fmodSystem->setFileSystem(FMODFileOpenCallback, FMODFileCloseCallback, FMODFileReadCallback, FMODFileSeekCallback,
                                -1);
    unk9C = flag;
    LoadAudioCategories();
    s_initThreadId = GetCurrentThreadId();
    return true;
}
