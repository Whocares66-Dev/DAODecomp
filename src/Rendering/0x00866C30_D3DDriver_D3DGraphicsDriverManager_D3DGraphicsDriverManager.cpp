// Candidate for 0x00866C30 D3DDriver::D3DGraphicsDriverManager::~D3DGraphicsDriverManager.

namespace std {
template<class T> struct vector {
    void* first;
    void* last;
    void* end;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Graphics {

class IExternalDeviceCaps {
public:
    virtual ~IExternalDeviceCaps() {}
};

class ExternalDeviceCaps : public IExternalDeviceCaps {
public:
    virtual ~ExternalDeviceCaps() {}
    std::vector<void*> a;      // +0x4 (caps-relative)
    int pad1C;                 // +0x10
    std::vector<void*> b;      // +0x14
    int pad28[2];              // +0x20..+0x28
};

class GraphicsDriverManager {
public:
    GraphicsDriverManager() {}
    virtual ~GraphicsDriverManager() {}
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
