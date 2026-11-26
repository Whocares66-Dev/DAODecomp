#include "Multithreading/ScopedLock.h"
#include "ECBase/ECString.h"
#include "ECFileAccess/Aliases.h"
#include "Renderer/MoviePlayerInternal.h"
#include <string.h>
#include "Graphics/GraphicsDriver.h"

// Graphics::GetDirectDriver 0x005278B0: Graphics.h declares it returning void*, which conflicts with GraphicsDriver.h
namespace Graphics { GraphicsDriver* GetDirectDriver(); }

// BinkVideo (no header declares it yet)
namespace BinkVideo {
void DestroyPlaneTextures(Graphics::GraphicsDriver* driver, void* frameBuffers);  // 0x004D68D0
void ReleaseDrawResources(Graphics::GraphicsDriver* driver);                      // 0x004D74F0
void CreateDrawResources(Graphics::GraphicsDriver* driver, unsigned int width, unsigned int height);  // 0x004D7540
int CreatePlaneTextures(Graphics::GraphicsDriver* driver, void* frameBuffers);    // 0x004D6960
}

extern "C" __declspec(dllimport) void __stdcall BinkGetFrameBuffersInfo(void* bink, void* info);
extern "C" __declspec(dllimport) void __stdcall BinkGetSummary(void* bink, void* summary);
extern "C" __declspec(dllimport) int __stdcall BinkGetKeyFrame(void* bink, int frame, int flags);
extern "C" __declspec(dllimport) int __stdcall BinkGoto(void* bink, int frame, int flags);

extern "C" __declspec(dllimport) void __stdcall BinkClose(void* bink);

// The Bink handle's frame count and rate (Bink's own structure; no header declares it)
struct BinkInfo {
    char pad0[8];
    int frames;          // +0x8
    char pad1[8];
    int frameRate;       // +0x14
    int frameRateDiv;    // +0x18
};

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
        BinkVideo::CreateDrawResources(Graphics::GetDirectDriver(), field4->GetDisplaySettings().width, field4->GetDisplaySettings().height);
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
        result = (float)(unsigned int)info->frames / ((float)(unsigned int)info->frameRate / (float)(unsigned int)info->frameRateDiv);
        BinkClose(bink);
    }
    return result;
}
