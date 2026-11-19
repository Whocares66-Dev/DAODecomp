// Candidate for 0x00865B00 D3DDriver::D3DGraphicsDriverManager::GetEnumeration.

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
    virtual void Initialize() = 0;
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

class CD3DEnumeration {
public:
    static CD3DEnumeration* Get();
    void EnumerateAdapters(void* d3d, void* isShaderModel2Capable);
};

namespace D3DDriver {

bool IsShaderModel2Capable();

class D3DGraphicsDriverManager : public Graphics::GraphicsDriverManager {
public:
    D3DGraphicsDriverManager();
    virtual CD3DEnumeration* GetEnumeration(bool param_1);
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
    CD3DEnumeration* enumeration;  // +0x38
    void* driver;              // +0x3C
    int driverRefCount;        // +0x40
    int bestAdapterIndex;      // +0x44
    int bestDeviceIndex;       // +0x48
    int bestComboIndex;        // +0x4C
    int pad50[15];             // +0x50..+0x8C
    unsigned int videoMemoryMiB; // +0x8C
};

// FUNCTION: 0x00865B00
CD3DEnumeration* D3DGraphicsDriverManager::GetEnumeration(bool param_1)
{
    CD3DEnumeration* p = enumeration;
    if (p == 0) {
        CD3DEnumeration* g = CD3DEnumeration::Get();
        enumeration = g;
        p = g;
    }
    else if (!param_1) {
        return p;
    }
    p->EnumerateAdapters((void*)direct3D9, (void*)IsShaderModel2Capable);
    return p;
}

}
