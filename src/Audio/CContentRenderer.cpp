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
#include "ECLog.h"
#include "EngineServices.h"
#include "EclipsePrivate/CContentRenderer_FMOD.h"
#include "Settings.h"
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
FMOD::System *g_fmodSystem;
extern unsigned char g_fmodUp;
namespace EclipsePrivate
{
class ReverbChannelGroup;
}
EclipsePrivate::ReverbChannelGroup *__cdecl CreateReverbChannelGroup(const ECBase::ECString &, int,
                                                                     EclipsePrivate::ReverbChannelGroup *, bool);
bool IsLogSuppressed();
#define LOG(line, message)                                                                                             \
    if (!IsLogSuppressed() && EngineServices::Get())                                                                   \
    ECLog::Log((ECLog *)EngineServices::GetLog(), L"..\\FMOD\\FMODInterface.cpp", line, 0x15, message)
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
        if (!IsLogSuppressed() && EngineServices::Get())
            ECLog::Log((ECLog *)EngineServices::GetLog(), L"..\\FMOD\\FMODInterface.cpp", 0x200, 0x15,
                       L"Error! You are using an old version of FMOD %08x. This "
                       L"program requires %08x\n",
                       version, 0x42401);
    }
    FMOD_CAPS caps;
    FMOD_SPEAKERMODE speaker = FMOD_SPEAKERMODE_STEREO;
    FMOD_RESULT result = g_fmodSystem->getDriverCaps(0, &caps, 0, 0, &speaker);
    if (settings->forceStereo)
        speaker = FMOD_SPEAKERMODE_STEREO;
    if (result == FMOD_OK)
    {
        if (speaker == FMOD_SPEAKERMODE_7POINT1 && settings->limitSurroundTo51)
            speaker = FMOD_SPEAKERMODE_5POINT1;
        if (g_fmodSystem->setSpeakerMode(speaker) == FMOD_OK)
            unk40 = speaker;
        ECBase::ECString name("Invalid");
        GetSpeakerModeName(&name);
        if (!IsLogSuppressed() && EngineServices::Get())
            ECLog::Log((ECLog *)EngineServices::GetLog(), L"..\\FMOD\\FMODInterface.cpp", 0x222, 0x15,
                       L"Speaker mode: %ls", name.c_str());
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
        else if (settings->usePcm16SoftwareOutput)
            g_fmodSystem->setSoftwareFormat(48000, FMOD_SOUND_FORMAT_PCM16, 0, 0, FMOD_DSP_RESAMPLER_CUBIC);
    }
    g_fmodSystem->setSoftwareChannels(settings->softwareChannels);
    g_fmodEventSystem->setPluginPath(0);
    if (settings->streamBufferBytes >= 0x2000)
        g_fmodSystem->setStreamBufferSize(settings->streamBufferBytes, FMOD_TIMEUNIT_RAWBYTES);
    FMOD_ADVANCEDSETTINGS advanced;
    memset(&advanced, 0, sizeof(advanced));
    advanced.cbsize = sizeof(advanced);
    advanced.maxADPCMcodecs = settings->maxAdpcmCodecs;
    advanced.maxMPEGcodecs = settings->maxMpegCodecs;
    advanced.eventqueuesize = 0x400;
    advanced.defaultDecodeBufferSize = 0xc80;
    g_fmodSystem->setAdvancedSettings(&advanced);
    if (g_fmodSystem->setOutput(FMOD_OUTPUTTYPE_DSOUND) != FMOD_OK)
        output = 0;
    result = g_fmodEventSystem->init(settings->maxEventChannels,
                                     FMOD_INIT_SOFTWARE_OCCLUSION | FMOD_INIT_VOL0_BECOMES_VIRTUAL, output,
                                     FMOD_EVENT_INIT_NORMAL);
    if (result == FMOD_ERR_OUTPUT_ALLOCATED)
    {
        g_fmodSystem->setSoftwareFormat(48000, FMOD_SOUND_FORMAT_PCM16, 0, 0, FMOD_DSP_RESAMPLER_LINEAR);
        result = g_fmodEventSystem->init(settings->maxEventChannels, FMOD_INIT_SOFTWARE_OCCLUSION, output,
                                         FMOD_EVENT_INIT_NORMAL);
        if (result == FMOD_ERR_OUTPUT_ALLOCATED)
        {
            g_fmodSystem->setSpeakerMode(FMOD_SPEAKERMODE_STEREO);
            unk40 = FMOD_SPEAKERMODE_STEREO;
            result = g_fmodEventSystem->init(settings->maxEventChannels, FMOD_INIT_SOFTWARE_OCCLUSION, output,
                                             FMOD_EVENT_INIT_NORMAL);
        }
    }
    if (result == FMOD_OK)
    {
        EclipsePrivate::ReverbChannelGroup *a = CreateReverbChannelGroup(L"0_master", 0, 0, false);
        if (a)
        {
            EclipsePrivate::ReverbChannelGroup *b = CreateReverbChannelGroup(L"1_masterDSP", 1, a, true);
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

// The exe shares this with other identical functions (0x00738C90).
void EclipsePrivate::CContentRenderer::vf20(int, int)
{
}
