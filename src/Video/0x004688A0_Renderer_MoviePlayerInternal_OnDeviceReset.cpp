#include <windows.h>
#include <string.h>

#include "Multithreading/ScopedLock.h"
#include "Graphics/IMoviePlayer.h"

namespace D3DDriver { class D3DSwapChain; }

namespace Graphics {
class GraphicsDriver;
GraphicsDriver* GetSubmitDriver();
GraphicsDriver* GetDirectDriver();
}

namespace BinkVideo {
void DestroyPlaneTextures(Graphics::GraphicsDriver* driver, int frameBuffers);
void ReleaseDrawResources(Graphics::GraphicsDriver* driver);
void CreateDrawResources(Graphics::GraphicsDriver* driver, unsigned int width, unsigned int height);
int CreatePlaneTextures(Graphics::GraphicsDriver* driver, void* frameBuffers);
}

extern "C" __declspec(dllimport) void __stdcall BinkGetFrameBuffersInfo(void* bink, void* info);
extern "C" __declspec(dllimport) void __stdcall BinkGetSummary(void* bink, void* summary);
extern "C" __declspec(dllimport) int __stdcall BinkGetKeyFrame(void* bink, int frame, int flags);
extern "C" __declspec(dllimport) int __stdcall BinkGoto(void* bink, int frame, int flags);

namespace Graphics {
struct DisplaySettings { int width, height; bool windowed; };
class GraphicsDriver {
public:
    virtual ~GraphicsDriver();
    virtual void ToggleFullscreen();
    virtual bool SetDisplayMode(int* width, int* height, bool windowed);
    virtual void CreateSwapChain();
    virtual D3DDriver::D3DSwapChain* CreateDefaultSwapChain(int p) = 0;
    virtual void DestroySwapChain();
    virtual DisplaySettings GetDisplaySettings() = 0;
};
}

namespace Renderer {
class MoviePlayerInternal : public Graphics::IMoviePlayer {
public:
    Graphics::GraphicsDriver* field4;
    Multithreading::Mutex mutex;
    void* binkHandle;
    int field2C;
    __forceinline void CreateMovieDrawResources()
    {
        BinkVideo::CreateDrawResources(Graphics::GetDirectDriver(), field4->GetDisplaySettings().width, field4->GetDisplaySettings().height);
    }
    void OnDeviceReset();
};
}

// FUNCTION: 0x004688A0
void Renderer::MoviePlayerInternal::OnDeviceReset()
{
    int summary[(0xac - 0x30) / 4];
    Multithreading::ScopedLock lock(&mutex, true);
    if (field4 != 0) {
        if (field2C != 0) {
            BinkVideo::DestroyPlaneTextures(Graphics::GetSubmitDriver(), field2C);
        }
        BinkVideo::ReleaseDrawResources(Graphics::GetSubmitDriver());
        CreateMovieDrawResources();
        if (field2C != 0 && binkHandle != 0) {
            memset((void*)field2C, 0, 0x98);
            BinkGetFrameBuffersInfo(binkHandle, (void*)(field2C + 0x20));
            BinkVideo::CreatePlaneTextures(Graphics::GetDirectDriver(), (void*)field2C);
            BinkGetSummary(binkHandle, summary);
            int key = BinkGetKeyFrame(binkHandle, summary[9], 2);
            BinkGoto(binkHandle, key, 0);
        }
    }
}
