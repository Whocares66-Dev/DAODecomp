#pragma once
#include "IExternalDeviceCaps.h"

// Keep the interface cleanup visible when destroying the embedded caps.
inline IExternalDeviceCaps::~IExternalDeviceCaps() {}

#include <vector>
// out of line in the exe (the caps destructor calls it for both vectors)
template<> __declspec(nothrow) void std::vector<void*>::_Tidy();
namespace Graphics {
class ExternalDeviceCaps : public IExternalDeviceCaps {
public:
    virtual ~ExternalDeviceCaps() {}
    virtual int GetTechnique();
    virtual void vf08();
    virtual int* GetValuePointer();
    std::vector<void*> vecA;
    std::vector<void*> vecB;
    int unk24;
};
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
