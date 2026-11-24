#pragma once
#include "ExternalDeviceCaps.h"

// Keep the interface cleanup visible when destroying the embedded caps.
inline IExternalDeviceCaps::~IExternalDeviceCaps() {}

namespace Graphics {
class GraphicsDriverManager {
public:
    virtual ~GraphicsDriverManager();
    virtual void AcquireGraphicsDriver() = 0;
    virtual void ReleaseDriver() = 0;
    virtual void Initialize() = 0;
    virtual void Shutdown();
    virtual void vf14() = 0;
    virtual void DestroyDriver() = 0;
    virtual void GetCurrentDriver() = 0;
    virtual void BuildExternalDeviceCaps();
    virtual void vf24();
    ExternalDeviceCaps caps;
    int direct3D9;
    int capabilitiesManager;
};
}
