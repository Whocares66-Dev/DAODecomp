#include <windows.h>
#include <string.h>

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

int __cdecl GetFormatColorBits(int format);

struct DisplayMode {
    unsigned int width;
    unsigned int height;
    unsigned int refresh;
    unsigned int format;
};

class IDirect3D9Stub {
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual unsigned long __stdcall Release();
    virtual void RegisterSoftwareDevice();
    virtual unsigned int GetAdapterCount();
    virtual void GetAdapterIdentifier();
    virtual unsigned int GetAdapterModeCount();
    virtual void EnumAdapterModes();
    virtual long GetAdapterDisplayMode(unsigned int adapter, DisplayMode* mode);
};

class D3DGraphicsDriverManager : public Graphics::GraphicsDriverManager {
public:
    D3DGraphicsDriverManager();
    virtual void GetEnumeration();
    virtual bool ApplyCreationParameterDefaults(int* p1, int* p2, int* p3);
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

// FUNCTION: 0x00865420
bool D3DGraphicsDriverManager::ApplyCreationParameterDefaults(int* p1, int* p2, int* p3)
{
    int* piVar1 = (int*)direct3D9;
    memset(p1, 0, 0x48);
    if (p3[0] == 0) {
        p1[0] = 0;
    } else {
        p1[0] = p2[0];
    }
    if (p3[1] == 0) {
        p1[1] = 1;
    } else {
        p1[1] = p2[1];
    }
    if (p3[2] == 0) {
        p1[0xc] = 1;
    } else {
        p1[0xc] = p2[0xc];
    }
    if (p3[3] == 0) {
        p1[2] = 0x15;
    } else {
        p1[2] = p2[2];
    }
    if (p3[4] == 0) {
        p1[3] = 0x40;
    } else {
        p1[3] = p2[3];
    }
    if (p3[5] == 0) {
        if (p1[0xc] != 0) {
            p1[4] = 0x280;
            p1[5] = 0x1e0;
        } else {
            DisplayMode mode;
            typedef long (__stdcall *GetAdapterDisplayModeFn)(void* self, unsigned int adapter, DisplayMode* mode);
            GetAdapterDisplayModeFn fn = (GetAdapterDisplayModeFn)(*(void***)piVar1)[8];
            fn(piVar1, (unsigned int)p1[0], &mode);
            p1[4] = mode.width;
            p1[5] = mode.height;
        }
    } else {
        p1[4] = p2[4];
        p1[5] = p2[5];
    }
    if (p3[6] == 0) {
        p1[6] = p1[2];
    } else {
        p1[6] = p2[6];
    }
    if (p3[7] == 0) {
        p1[7] = 1;
    } else {
        p1[7] = p2[7];
    }
    if (p3[8] == 0) {
        p1[9] = 0;
    } else {
        p1[9] = p2[9];
    }
    if (p3[9] == 0) {
        p1[10] = 1;
    } else {
        p1[10] = p2[10];
    }
    if (p3[10] == 0 && p3[11] == 0) {
        p1[0xd] = 1;
        p1[0xe] = ((unsigned int)GetFormatColorBits(p1[6]) < 8 ? 5 : 0) + 0x4b;
    } else {
        p1[0xd] = p2[0xd];
        p1[0xe] = p2[0xe];
    }
    if (p3[12] == 0) {
        p1[0xf] = 0;
    } else {
        p1[0xf] = p2[0xf];
    }
    if (p3[13] == 0) {
        p1[0x10] = 0;
    } else {
        p1[0x10] = p2[0x10];
    }
    return true;
}

}
