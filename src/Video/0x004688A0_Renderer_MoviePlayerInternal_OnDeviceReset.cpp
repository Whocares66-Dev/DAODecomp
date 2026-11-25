#include <string.h>
#include "Multithreading/ScopedLock.h"
#include "Graphics/GraphicsDriver.h"
#include "Renderer/MoviePlayerInternal.h"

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
