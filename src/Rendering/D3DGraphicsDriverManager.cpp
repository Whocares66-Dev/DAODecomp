#include <windows.h>
#include "Graphics/GraphicsDriverManager.h" // verified class header (tools/adopt.py)
#include "Graphics/GraphicsDriverManager.h"

namespace D3DDriver
{

class D3DGraphicsCapabilitiesDriverManager
{
public:
    D3DGraphicsCapabilitiesDriverManager(int d3d)
        : direct3D9(d3d)
    {
    }
    virtual ~D3DGraphicsCapabilitiesDriverManager() { }
    int direct3D9;
};

class IDirect3D9Stub
{
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual unsigned long __stdcall Release();
};

class D3DGraphicsDriverManager : public Graphics::GraphicsDriverManager
{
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
    virtual Graphics::GraphicsDriver* AcquireGraphicsDriver(
        HWND__*, unsigned int*, unsigned int*, unsigned char, bool, bool, unsigned char, bool, int, int);
    virtual void ReleaseDriver();
    virtual bool Initialize();
    virtual void Shutdown();
    virtual void vf14();
    virtual void DestroyDriver();
    virtual Graphics::GraphicsDriver* GetCurrentDriver();
    virtual Graphics::ExternalDeviceCaps* BuildExternalDeviceCaps();
    virtual unsigned int vf24();
    bool initialized; // +0x34
    void* enumeration; // +0x38
    void* driver; // +0x3C
    int driverRefCount; // +0x40
    int bestAdapterIndex; // +0x44
    int bestDeviceIndex; // +0x48
    int bestComboIndex; // +0x4C
    int pad50[15]; // +0x50..+0x8C
    unsigned int videoMemoryMiB; // +0x8C
};

namespace D3DDriver
{

    class D3DGraphicsDriverManager : public Graphics::GraphicsDriverManager
    {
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
        virtual Graphics::GraphicsDriver* AcquireGraphicsDriver(
            HWND__*, unsigned int*, unsigned int*, unsigned char, bool, bool, unsigned char, bool, int, int);
        virtual void ReleaseDriver();
        virtual bool Initialize();
        virtual void Shutdown();
        virtual void vf14();
        virtual void DestroyDriver();
        virtual Graphics::GraphicsDriver* GetCurrentDriver();
        virtual Graphics::ExternalDeviceCaps* BuildExternalDeviceCaps();
        virtual unsigned int vf24();
        bool initialized; // +0x34
        void* enumeration; // +0x38
        void* driver; // +0x3C
        int driverRefCount; // +0x40
        int bestAdapterIndex; // +0x44
        int bestDeviceIndex; // +0x48
        int bestComboIndex; // +0x4C
        int pad50[15]; // +0x50..+0x8C
        unsigned int videoMemoryMiB; // +0x8C
    };

    // From src/Rendering/0x00865370_D3DDriver_D3DGraphicsDriverManager_Shutdown.cpp
    // FUNCTION: 0x00865370
    void D3DGraphicsDriverManager::Shutdown()
    {
        if (capabilitiesManager != 0) {
            delete (D3DGraphicsCapabilitiesDriverManager*)capabilitiesManager;
            capabilitiesManager = 0;
        }
        DestroyDriver();
        if (direct3D9 != 0) {
            do {
            } while (((IDirect3D9Stub*)direct3D9)->Release() > 0);
            direct3D9 = 0;
        }
    }

}

// From src/Rendering/0x008678A0_D3DDriver_D3DGraphicsDriverManager_D3DGraphicsDriverManager.cpp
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
