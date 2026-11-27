#include "Multithreading/ScopedLock.h"
#include "ECBase/ECString.h"
#include "ECFileAccess/Aliases.h"
#include "Renderer/MoviePlayerInternal.h"
#include <string.h>
#include "Graphics/GraphicsDriver.h"
#include <windows.h>

namespace Graphics {
GraphicsDriver* GetDirectDriver();
}


namespace BinkVideo {
void DestroyPlaneTextures(Graphics::GraphicsDriver* driver, void* frameBuffers);
}


namespace BinkVideo {
void ReleaseDrawResources(Graphics::GraphicsDriver* driver);
}


namespace BinkVideo {
void CreateDrawResources(Graphics::GraphicsDriver* driver, unsigned int width, unsigned int height);
}


namespace BinkVideo {
int CreatePlaneTextures(Graphics::GraphicsDriver* driver, void* frameBuffers);
}


extern "C" __declspec(dllimport) void __stdcall BinkGetFrameBuffersInfo(void* bink, void* info);

extern "C" __declspec(dllimport) void __stdcall BinkGetSummary(void* bink, void* summary);

extern "C" __declspec(dllimport) int __stdcall BinkGetKeyFrame(void* bink, int frame, int flags);

extern "C" __declspec(dllimport) int __stdcall BinkGoto(void* bink, int frame, int flags);

extern "C" __declspec(dllimport) void __stdcall BinkClose(void* bink);

struct BinkInfo {
    char pad0[8];
    int frames; // +0x8
    char pad1[8];
    int frameRate; // +0x14
    int frameRateDiv; // +0x18
};

extern "C" __declspec(dllimport) void* __stdcall BinkOpenDirectSound(unsigned int param);

extern "C" __declspec(dllimport) int __stdcall BinkSetSoundSystem(void* open, void* param);

extern "C" __declspec(dllimport) void __stdcall BinkSetVolume(void* bink, int channel, int volume);

struct BinkHandleData {
    char pad0[0xd0];
    int count;
    char pad1[0x250 - 0xd4];
    int* channels;
};

namespace BinkVideo {
void DestroyPlaneTextures(void* driver, void* handle);
}


void* __cdecl GetSubmitDriver();

extern "C" __declspec(dllimport) void __stdcall BinkPause(void* handle, int pause);

extern "C" __declspec(dllimport) void __stdcall BinkClose(void* handle);

// FUNCTION: 0x00468250
int Renderer::MoviePlayerInternal::SetDirectSound(void* sound)
{
    if (sound != 0) {
        return BinkSetSoundSystem(BinkOpenDirectSound, sound);
    }
    return -1;
}

// FUNCTION: 0x00468270
void Renderer::MoviePlayerInternal::ApplyVolume()
{
    int vol;
    if (hasVolume) {
        vol = volume;
    } else {
        vol = 0;
    }
    if (binkHandle != 0) {
        void (__stdcall *setVol)(void*, int, int) = BinkSetVolume;
        for (int i = 0; i < ((BinkHandleData*)binkHandle)->count; ++i) {
            setVol(binkHandle, ((BinkHandleData*)binkHandle)->channels[i], vol);
        }
    }
}

// FUNCTION: 0x004682D0
void Renderer::MoviePlayerInternal::SetCropToFill(bool cover)
{
    {
        Multithreading::ScopedLock lock(&mutex, true);
        cropToFill = cover;
    }
}

// FUNCTION: 0x004683C0
void Renderer::MoviePlayerInternal::DestroyFrameBuffers()
{
    Multithreading::ScopedLock lock(&mutex, true);
    if (field4 != 0) {
        void* h = frameBuffers;
        if (h != 0) {
            BinkVideo::DestroyPlaneTextures(GetSubmitDriver(), h);
            delete (char*)frameBuffers;
            frameBuffers = 0;
        }
    }
}

// FUNCTION: 0x00468480
bool Renderer::MoviePlayerInternal::IsPlaying()
{
    bool result;
    {
        Multithreading::ScopedLock lock(&mutex, true);
        result = playing;
    }
    return result;
}

// FUNCTION: 0x004684B0
void Renderer::MoviePlayerInternal::SetHidden(bool suspended)
{
    Multithreading::ScopedLock lock(&mutex, true);
    hidden = suspended;
}

// FUNCTION: 0x004684E0
void Renderer::MoviePlayerInternal::Pause(bool pause)
{
    Multithreading::ScopedLock lock(&mutex, true);
    if (binkHandle != 0) {
        BinkPause(binkHandle, pause ? 1 : 0);
    }
}

// FUNCTION: 0x00468520
void Renderer::MoviePlayerInternal::Close()
{
    Multithreading::ScopedLock lock(&mutex, true);
    if (binkHandle != 0) {
        BinkClose(binkHandle);
        binkHandle = 0;
        DestroyFrameBuffers();
        flag46 = false;
        playing = false;
    }
}

// From src/Video/0x004688A0_Renderer_MoviePlayerInternal_OnDeviceReset.cpp
// FUNCTION: 0x004688A0
void Renderer::MoviePlayerInternal::OnDeviceReset()
{
    int summary[(0xac - 0x30) / 4];
    Multithreading::ScopedLock lock(&mutex, true);
    if (field4 != 0) {
        if (frameBuffers != 0) {
            BinkVideo::DestroyPlaneTextures(Graphics::GetSubmitDriver(), frameBuffers);
        }
        BinkVideo::ReleaseDrawResources(Graphics::GetSubmitDriver());
        BinkVideo::CreateDrawResources(
            Graphics::GetDirectDriver(), field4->GetDisplaySettings().width, field4->GetDisplaySettings().height);
        if (frameBuffers != 0 && binkHandle != 0) {
            memset(frameBuffers, 0, 0x98);
            BinkGetFrameBuffersInfo(binkHandle, (char*)frameBuffers + 0x20);
            BinkVideo::CreatePlaneTextures(Graphics::GetDirectDriver(), frameBuffers);
            BinkGetSummary(binkHandle, summary);
            int key = BinkGetKeyFrame(binkHandle, summary[9], 2);
            BinkGoto(binkHandle, key, 0);
        }
    }
}

// FUNCTION: 0x004689F0
void Renderer::MoviePlayerInternal::SetElapsedTime(float seconds)
{
    Multithreading::ScopedLock lock(&mutex, true);
    field48 = seconds;
}

// FUNCTION: 0x00468A20
void Renderer::MoviePlayerInternal::Stop()
{
    {
        Multithreading::ScopedLock lock(&mutex, true);
        Close();
    }
}

// From src/Video/0x00468BF0_Renderer_MoviePlayerInternal_GetDuration.cpp
// FUNCTION: 0x00468BF0
float Renderer::MoviePlayerInternal::GetDuration(const ECBase::ECString& name)
{
    float result = -1.0f;
    Multithreading::ScopedLock lock(&mutex, true);
    ECBase::ECString path = ECFileAccess::Aliases::Get()->Path(name);
    void* bink = OpenBink(path, 0x400);
    if (bink != 0) {
        BinkInfo* info = (BinkInfo*)bink;
        result = (float)(unsigned int)info->frames
            / ((float)(unsigned int)info->frameRate / (float)(unsigned int)info->frameRateDiv);
        BinkClose(bink);
    }
    return result;
}

// FUNCTION: 0x00468E10
void Renderer::MoviePlayerInternal::SetSoundEnabled(bool enabled)
{
    hasVolume = enabled;
}

// From src/Video/0x00469390_Renderer_MoviePlayerInternal_Play.cpp
// FUNCTION: 0x00469390
bool Renderer::MoviePlayerInternal::Play(const ECBase::ECString& name, bool loop)
{
    Multithreading::ScopedLock lock(&mutex, true);
    Stop();
    field48 = 0.0f;
    ECBase::ECString path = ECFileAccess::Aliases::Get()->Path(name);
    if (field4 != 0) {
        OpenMovie(path, loop);
        CreateFrameBuffers();
        playing = true;
    }
    ApplyVolume();
    return true;
}
