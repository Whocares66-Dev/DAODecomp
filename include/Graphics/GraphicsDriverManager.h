#pragma once
#include "ExternalDeviceCaps.h"
struct IDirect3D9;

struct HWND__;

// Keep the interface cleanup visible when destroying the embedded caps.
inline IExternalDeviceCaps::~IExternalDeviceCaps()
{
}

namespace Graphics
{
class GraphicsDriver;
class GraphicsCapabilitiesDriverManager;
// The driver manager interface: vftable slots 0 to 9
// (D3DDriver::D3DGraphicsDriverManager overrides them all).
class GraphicsDriverManager
{
  public:
    virtual ~GraphicsDriverManager();
    virtual GraphicsDriver *AcquireGraphicsDriver(HWND__ *hwnd, unsigned int *width, unsigned int *height,
                                                  unsigned char samples, bool windowed, bool depth,
                                                  unsigned char stencil, bool useHAL, int p9, int p10) = 0;
    virtual void ReleaseDriver() = 0;
    virtual bool Initialize() = 0;
    virtual void Shutdown();
    virtual GraphicsCapabilitiesDriverManager *GetCapabilitiesManager() = 0;
    virtual void DestroyDriver() = 0;
    virtual GraphicsDriver *GetCurrentDriver() = 0; // slot 7 (0x1C): D3D's 0x008653B0 is a jmp to
                                                    // Graphics::GetCurrentDriver 0x005278C0, which
                                                    // returns the GraphicsDriver*
    virtual ExternalDeviceCaps *BuildExternalDeviceCaps();
    virtual unsigned int GetVideoMemoryMiB(); // slot 9 (0x24): base 0x004137B0 returns 0; D3D returns the video
                                              // memory MiB at +0x8C, compared unsigned by AutoDetectVideoSettings
                                              // 0x004590B0
    ExternalDeviceCaps caps;
    IDirect3D9 *direct3D9;
    GraphicsCapabilitiesDriverManager *capabilitiesManager;
};
} // namespace Graphics
