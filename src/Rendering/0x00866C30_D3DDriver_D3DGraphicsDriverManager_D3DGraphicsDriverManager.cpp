// Candidate for 0x00866C30 D3DDriver::D3DGraphicsDriverManager::~D3DGraphicsDriverManager.

#include "Graphics/GraphicsDriverManager.h"  // verified class header (tools/adopt.py)
// The manager header also declares its embedded caps type. Keep the standalone layout scoped here.
namespace StandaloneCaps {
#include "Graphics/ExternalDeviceCaps.h"
}
typedef char CapsLayoutSizeCheck[
    sizeof(Graphics::ExternalDeviceCaps) == sizeof(StandaloneCaps::Graphics::ExternalDeviceCaps) ? 1 : -1];

inline Graphics::GraphicsDriverManager::~GraphicsDriverManager() {}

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

// FUNCTION: 0x00866C30
D3DGraphicsDriverManager::~D3DGraphicsDriverManager()
{
    Shutdown();
}

}

