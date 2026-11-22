#include <windows.h>
#include <ddraw.h>

extern int DAT_00B47EB4;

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
    void QueryVideoMemory();
};

struct DDSCAPS2Stub {
    unsigned int dwCaps;
    unsigned int dwCaps2;
    unsigned int dwCaps3;
    unsigned int dwCaps4;
};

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
