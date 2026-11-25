#pragma once
#include "ExternalDeviceCaps.h"

struct HWND__;

// Keep the interface cleanup visible when destroying the embedded caps.
inline IExternalDeviceCaps::~IExternalDeviceCaps() {}

namespace Graphics {
class GraphicsDriver;
// The driver manager interface: vftable slots 0 to 9 (D3DDriver::D3DGraphicsDriverManager overrides them all).
class GraphicsDriverManager {
public:
    virtual ~GraphicsDriverManager();
    virtual GraphicsDriver* AcquireGraphicsDriver(HWND__* hwnd, unsigned int* width, unsigned int* height, unsigned char samples, bool windowed, bool depth, unsigned char stencil, bool vsync, int p9, int p10) = 0;
    virtual void ReleaseDriver() = 0;
    virtual bool Initialize() = 0;
    virtual void Shutdown();
    virtual void vf14() = 0;
    virtual void DestroyDriver() = 0;
    virtual GraphicsDriver* GetCurrentDriver() = 0;  // slot 7 (D3D: 0x008653B0, jmp Graphics::GetCurrentDriver 0x005278C0, the current driver)
    virtual ExternalDeviceCaps* BuildExternalDeviceCaps();
    virtual void vf24();
    ExternalDeviceCaps caps;
    int direct3D9;
    int capabilitiesManager;
};
}
