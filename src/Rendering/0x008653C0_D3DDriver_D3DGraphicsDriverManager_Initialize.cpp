#include <windows.h>
#include <new>

void* operator_new(unsigned int size);
extern "C" void* WINAPI Direct3DCreate9(unsigned int sdkVersion);

namespace Graphics {

class ExternalDeviceCaps {
public:
    ExternalDeviceCaps();
    int pad0[10];   // 0x28 bytes
};

class GraphicsDriverManager {
public:
    GraphicsDriverManager() {}
    virtual ~GraphicsDriverManager();
    virtual void AcquireGraphicsDriver() = 0;
    virtual void ReleaseDriver() = 0;
    virtual bool Initialize() = 0;
    virtual void Shutdown();
    virtual void vf14() = 0;
    virtual void DestroyDriver() = 0;
    virtual void GetCurrentDriver() = 0;
    virtual void BuildExternalDeviceCaps();
    virtual void vf24();
    ExternalDeviceCaps caps;   // +0x04
    int direct3D9;             // +0x2C
    int capabilitiesManager;   // +0x30
};

}

namespace D3DDriver {

class D3DGraphicsCapabilitiesDriverManager {
public:
    D3DGraphicsCapabilitiesDriverManager(int d3d) : direct3D9(d3d) {}
    virtual ~D3DGraphicsCapabilitiesDriverManager() {}
    int direct3D9;
};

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
    virtual bool Initialize();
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

// FUNCTION: 0x008653C0
bool D3DGraphicsDriverManager::Initialize()
{
    direct3D9 = (int)Direct3DCreate9(0x20);
    if (direct3D9 == 0) {
        return false;
    }
    D3DGraphicsCapabilitiesDriverManager* m = (D3DGraphicsCapabilitiesDriverManager*)operator_new(8);
    D3DGraphicsCapabilitiesDriverManager* p;
    if (m != 0) {
        p = new (m) D3DGraphicsCapabilitiesDriverManager(direct3D9);
    } else {
        p = 0;
    }
    capabilitiesManager = (int)p;
    initialized = true;
    return true;
}

}
