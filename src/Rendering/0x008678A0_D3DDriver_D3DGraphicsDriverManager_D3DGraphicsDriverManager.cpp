// Candidate for 0x008678A0 D3DDriver::D3DGraphicsDriverManager::D3DGraphicsDriverManager.

// The embedded ExternalDeviceCaps declaration omits the out-of-line constructor
// declared by Graphics/ExternalDeviceCaps.h. Supply it alongside the last member.
#define unk24 unk24; ExternalDeviceCaps()
#include "Graphics/GraphicsDriverManager.h"
#undef unk24

namespace D3DDriver {

class D3DGraphicsDriverManager : public Graphics::GraphicsDriverManager {
public:
    D3DGraphicsDriverManager();
    virtual void GetEnumeration();
    virtual void ApplyCreationParameterDefaults();
    virtual void ModeSatisfiesRequest();
    virtual void ScoreModeAgainstRequest();
    virtual void FitCreationParametersToMode();
    virtual void ResetDevice();
    virtual void FindClosestDisplayResolution();
    virtual void FindBestCreationParameters();
    virtual ~D3DGraphicsDriverManager();
    virtual void AcquireGraphicsDriver();
    virtual void ReleaseDriver();
    virtual void Initialize();
    virtual void Shutdown();
    virtual void vf14();
    virtual void DestroyDriver();
    virtual void GetCurrentDriver();
    virtual void BuildExternalDeviceCaps();
    virtual void vf24();
    bool initialized;          // +0x34
    void* enumeration;         // +0x38
    void* driver;              // +0x3C
    int driverRefCount;        // +0x40
    int bestAdapterIndex;      // +0x44
    int bestDeviceIndex;       // +0x48
    int bestComboIndex;        // +0x4C
    int pad50[15];             // +0x50..+0x8C
    unsigned int videoMemoryMiB; // +0x8C
};

// FUNCTION: 0x008678A0
D3DGraphicsDriverManager::D3DGraphicsDriverManager()
{
    enumeration = 0;
    driver = 0;
    driverRefCount = 0;
    bestAdapterIndex = 0;
    bestDeviceIndex = 0;
    bestComboIndex = 0;
    videoMemoryMiB = 0;
    initialized = false;
    direct3D9 = 0;
    capabilitiesManager = 0;
}

}
