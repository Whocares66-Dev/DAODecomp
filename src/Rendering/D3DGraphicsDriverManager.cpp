#include <windows.h>
#include "Graphics/GraphicsDriverManager.h" // verified class header (tools/adopt.py)
#include "Graphics/GraphicsDriverManager.h"
#include "D3DDriver/D3DGraphicsCapabilitiesDriverManager.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include <new>
#include "Graphics/ExternalDeviceCaps.h"  // verified class header (tools/adopt.py)
#include <ddraw.h>
#include "Graphics/GraphicsDriverManager.h"  // verified class header (tools/adopt.py)

namespace D3DDriver {

extern int DAT_00B47EB4;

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
    virtual Graphics::GraphicsDriver* AcquireGraphicsDriver(HWND__*, unsigned int*, unsigned int*, unsigned char, bool, bool, unsigned char, bool, int, int);
    virtual void ReleaseDriver();
    virtual bool Initialize();
    virtual void Shutdown();
    virtual void vf14();
    virtual void DestroyDriver();
    virtual Graphics::GraphicsDriver* GetCurrentDriver();
    virtual Graphics::ExternalDeviceCaps* BuildExternalDeviceCaps();
    virtual unsigned int vf24();
    bool initialized;          // +0x34
    void* enumeration;         // +0x38
    void* driver;              // +0x3C
    int driverRefCount;        // +0x40
    int bestAdapterIndex;      // +0x44
    int bestDeviceIndex;       // +0x48
    int bestComboIndex;        // +0x4C
    int pad50[15];             // +0x50..+0x8C
    unsigned int videoMemoryMiB; // +0x8C
    void QueryVideoMemory();
};

struct DDSCAPS2Stub {
    unsigned int dwCaps;
    unsigned int dwCaps2;
    unsigned int dwCaps3;
    unsigned int dwCaps4;
};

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
    virtual Graphics::GraphicsDriver* AcquireGraphicsDriver(HWND__*, unsigned int*, unsigned int*, unsigned char, bool, bool, unsigned char, bool, int, int);
    virtual void ReleaseDriver();
    virtual bool Initialize();
    virtual void Shutdown();
    virtual void vf14();
    virtual void DestroyDriver();
    virtual Graphics::GraphicsDriver* GetCurrentDriver();
    virtual Graphics::ExternalDeviceCaps* BuildExternalDeviceCaps();
    virtual unsigned int vf24();
    bool initialized;          // +0x34
    void* enumeration;         // +0x38
    void* driver;              // +0x3C
    int driverRefCount;        // +0x40
    int bestAdapterIndex;      // +0x44
    int bestDeviceIndex;       // +0x48
    int bestComboIndex;        // +0x4C
    int pad50[15];             // +0x50..+0x8C
    unsigned int videoMemoryMiB; // +0x8C
    static D3DGraphicsDriverManager* Get();
};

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

// From src/Rendering/0x008653C0_D3DDriver_D3DGraphicsDriverManager_Initialize.cpp
// FUNCTION: 0x008653C0
bool D3DGraphicsDriverManager::Initialize()
{
    direct3D9 = (int)Direct3DCreate9(0x20);
    if (direct3D9 == 0) {
        return false;
    }
    D3DGraphicsCapabilitiesDriverManager* m = (D3DGraphicsCapabilitiesDriverManager*)::operator new(8);
    D3DGraphicsCapabilitiesDriverManager* p;
    if (m != 0) {
        p = new (m) D3DGraphicsCapabilitiesDriverManager((void*)direct3D9);
    } else {
        p = 0;
    }
    capabilitiesManager = (int)p;
    initialized = true;
    return true;
}

}

// From src/Rendering/0x00865660_D3DDriver_D3DGraphicsDriverManager_QueryVideoMemory.cpp
// FUNCTION: 0x00865660
void D3DGraphicsDriverManager::QueryVideoMemory()
{
    videoMemoryMiB = 0;
    IDirectDraw7* dd = 0;
    DWORD total;
    DWORD freeMem;
    HMODULE module = LoadLibraryW(L"ddraw.dll");
    if (module != 0) {
        FARPROC createEx = GetProcAddress(module, "DirectDrawCreateEx");
        if (createEx != 0) {
            FARPROC enumEx = GetProcAddress(module, "DirectDrawEnumerateExA");
            if (enumEx != 0) {
                if (((int (__stdcall*)(void*, IDirectDraw7**, void*, void*))createEx)(0, &dd, &DAT_00B47EB4, 0) >= 0) {
                    dd->SetCooperativeLevel(0, 8);
                    total = 0;

                    unsigned int best = 0xffffffff;
                    DDSCAPS2 caps;
                    ZeroMemory(&caps, sizeof(caps));
                    caps.dwCaps = 0x4200;
                    dd->GetAvailableVidMem(&caps, &total, &freeMem);
                    if (total > 0 && total < best) best = total;

                    caps.dwCaps = 0x10007000;
                    dd->GetAvailableVidMem(&caps, &total, &freeMem);
                    if (total > 0 && total < best) best = total;

                    caps.dwCaps = 0x10005000;
                    dd->GetAvailableVidMem(&caps, &total, &freeMem);
                    if (total > 0 && total < best) best = total;

                    caps.dwCaps = 0x10004040;
                    dd->GetAvailableVidMem(&caps, &total, &freeMem);
                    if (total > 0 && total < best) best = total;

                    unsigned int rounded;
                    if (best == 0xffffffff) {
                        rounded = 0;
                    } else if (best <= 0x1000000) {
                        rounded = (best + 0x7fffff) & 0xff800000;
                    } else if (best <= 0x4000000) {
                        rounded = (best + 0x1ffffff) & 0xfe000000;
                    } else {
                        rounded = (best + 0x3ffffff) & 0xfc000000;
                    }
                    videoMemoryMiB = rounded >> 20;

                    dd->Release();
                }
            }
        }
    }
}

}

// From src/Rendering/0x00867E30_D3DDriver_D3DGraphicsDriverManager_Get.cpp
// FUNCTION: 0x00867E30
D3DGraphicsDriverManager* D3DGraphicsDriverManager::Get()
{
    static D3DGraphicsDriverManager s_instance;
    if (!s_instance.initialized) {
        // The verified interface declares void; this implementation returns status in AL.
        typedef bool (D3DGraphicsDriverManager::*InitializeStatus)();
        if (!(s_instance.*reinterpret_cast<InitializeStatus>(&D3DGraphicsDriverManager::Initialize))()) {
            return 0;
        }
    }
    return &s_instance;
}

}
