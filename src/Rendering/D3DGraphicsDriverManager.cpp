#include <windows.h>
#include "Graphics/GraphicsDriverManager.h"
#include "D3DDriver/D3DGraphicsCapabilitiesDriverManager.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include <new>
#include "Graphics/ExternalDeviceCaps.h"
#include <ddraw.h>
#include <string.h>
#include "D3DDriver/D3DGraphicsDriver.h"
#include <d3d9.h>
#include "D3DAdapterInfo.h"
#include "D3DDeviceCombo.h"
#include <stdlib.h>
#include "ECBase/ECDynArray.h"
#include "D3DDeviceInfo.h"

namespace D3DDriver {
extern int DAT_00B47EB4;
}


namespace D3DDriver {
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
}
}


namespace D3DDriver {
namespace D3DDriver {
struct DDSCAPS2Stub {
    unsigned int dwCaps;
    unsigned int dwCaps2;
    unsigned int dwCaps3;
    unsigned int dwCaps4;
};
}
}


namespace D3DDriver {
namespace D3DDriver {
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
}
}
}


namespace D3DDriver {
namespace D3DDriver {
namespace D3DDriver {
namespace D3DDriver {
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
}
}
}
}


namespace D3DDriver {
namespace D3DDriver {
namespace D3DDriver {
namespace D3DDriver {
class IDirect3D9Stub
{
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual unsigned long __stdcall Release();
};
}
}
}
}


namespace D3DDriver {
namespace D3DDriver {
namespace D3DDriver {
namespace D3DDriver {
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
}
}
}
}


namespace D3DDriver {
namespace D3DDriver {
namespace D3DDriver {
namespace D3DDriver {
namespace D3DDriver {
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
}
}
}
}
}


namespace D3DDriver {
int __cdecl GetFormatColorBits(int format);
}


namespace D3DDriver {
struct DisplayMode {
    unsigned int width;
    unsigned int height;
    unsigned int refresh;
    unsigned int format;
};
}


namespace D3DDriver {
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
}


namespace D3DDriver {
class D3DGraphicsDriverManager;
}


namespace D3DDriver {
struct BehaviorOut;
}


namespace D3DDriver {
struct DeviceCaps;
}


namespace D3DDriver {
void __stdcall ChooseBehaviorFlags(BehaviorOut*, DeviceCaps*);
}


namespace D3DDriver {
class CD3DEnumeration;
}


struct Request {
    int deviceType;     // 0
    int adapter;        // 4
    D3DFORMAT backFmt;        // 8
    int flags;          // 0xc
    int width;          // 0x10
    int height;         // 0x14
    D3DFORMAT depthFmt;       // 0x18
    int pad1c;
    int msType;         // 0x20
    int msQuality;      // 0x24
    int pad28[2];
    int windowed;       // 0x30
    int pad34;
    unsigned vsync;     // 0x38
    int pad3c;
    int refresh;        // 0x40
};

namespace D3DDriver {
int GetFormatColorBits(int format);
}


inline Graphics::GraphicsDriverManager::~GraphicsDriverManager() {}

namespace D3DDriver {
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

namespace D3DDriver {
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

// FUNCTION: 0x00865410
void D3DDriver::D3DGraphicsDriverManager::ReleaseDriver()
{
    driverRefCount -= 1;
}

namespace D3DDriver {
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

namespace D3DDriver {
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

namespace D3DDriver {
// FUNCTION: 0x00865830
void D3DGraphicsDriverManager::DestroyDriver()
{
    delete driver;
    driver = 0;
}
}

namespace D3DDriver {
// FUNCTION: 0x00865860
D3DGraphicsDriver* D3DGraphicsDriverManager::AcquireGraphicsDriver(HWND hwnd, unsigned int* width, unsigned int* height, unsigned char samples, bool windowed, bool depth, unsigned char stencil, bool vsync, int p9, int p10)
{
    if (driver) { ++driverRefCount; return (D3DGraphicsDriver*)((Graphics::GraphicsDriver*)driver); }
    GetEnumeration(true);
    int options[15];
    options[0]=2; options[1]=2; options[2]=2; options[3]=0; options[4]=0;
    options[5]=windowed ? 1 : 2;
    options[6]=2; options[7]=0; options[8]=2; options[9]=2;
    options[10]=(stencil || depth) ? 2 : 0;
    options[11]=2; options[12]=0; options[13]=0; options[14]=2;
    CreationParameters cp;
    memset(&cp,0,0x48);
    cp.pp.Windowed=windowed;
    cp.pp.BackBufferWidth=*width;
    cp.adapter=0;
    cp.pp.BackBufferHeight=*height;
    cp.type=*(volatile bool*)&vsync ? D3DDEVTYPE_HAL : D3DDEVTYPE_REF;
    cp.pp.SwapEffect=D3DSWAPEFFECT_DISCARD;
    *(volatile UINT*)&cp.pp.PresentationInterval=0x80000000;
    if (depth) { cp.pp.EnableAutoDepthStencil=1; if (stencil) *(volatile D3DFORMAT*)&cp.pp.AutoDepthStencilFormat=D3DFMT_D24S8; else cp.pp.AutoDepthStencilFormat=D3DFMT_D32; }
    else cp.pp.EnableAutoDepthStencil=0;
    cp.pp.BackBufferFormat=D3DFMT_A8R8G8B8;
    if (!FindBestCreationParameters(&cp,(int*)&cp,options,hwnd,0,false)) return (D3DGraphicsDriver*)(0);
    IDirect3D9* d3d = (IDirect3D9*)direct3D9;
    bool special = false;
    if (cp.type != D3DDEVTYPE_NULLREF) {
        D3DCAPS9 caps;
        d3d->GetDeviceCaps(cp.adapter,cp.type,&caps);
        ChooseBehaviorFlags((BehaviorOut*)&cp,(DeviceCaps*)&caps);
    } else {
        cp.behavior |= 0x40;
        special = true;
        memset(&cp.pp,0,0x38);
        cp.pp.SwapEffect=D3DSWAPEFFECT_COPY;
    }
    cp.behavior |= 4;
    D3DGraphicsDriver* p = new D3DGraphicsDriver((unsigned int*)&cp, windowed, this, hwnd);
    if (!ResetDevice(hwnd,&cp,p,false) && !special) {
        delete p;
        return (D3DGraphicsDriver*)(0);
    }
    p->QueryTextureFilterSupport();
    driver=p;
    driverRefCount=1;
    if (p) { p->ApplyWindowStyle(); p->UpdateAspectCorrection(); }
    return (D3DGraphicsDriver*)((Graphics::GraphicsDriver*)p);
}
}

namespace D3DDriver {
// FUNCTION: 0x00866250
bool D3DGraphicsDriverManager::FindClosestDisplayResolution(D3DDeviceCombo* combo, D3DDISPLAYMODE wanted, D3DDISPLAYMODE* out)
{
    D3DDISPLAYMODE best;
    ZeroMemory(&best, sizeof(best));
    ECBase::ECDynArray<D3DDISPLAYMODE>* v = &combo->adapterInfo->displayModeList;
    int bestDist = 100000;
    unsigned int count = v->size();
    unsigned int i = 0;
    if (count > 0) {
        do {
            D3DDISPLAYMODE* e = &(*v)[i];
            D3DDISPLAYMODE cur = *e;
            if (cur.Format == combo->AdapterFormat) {
                int d = abs((int)cur.Width - (int)wanted.Width) + abs((int)cur.Height - (int)wanted.Height);
                if (d < bestDist) {
                    best = *e;
                    bestDist = d;
                    if (d == 0) break;
                }
            }
            ++i;
        } while (i < (unsigned int)count);
    }
    if (best.Width == 0) {
        *out = wanted;
        return false;
    }
    *out = best;
    return true;
}
}

// FUNCTION: 0x00866410
float D3DDriver::D3DGraphicsDriverManager::ScoreModeAgainstRequest(D3DDeviceCombo* a, int* request, D3DDISPLAYMODE* c)
{
    Request* b = (Request*)request;
    float score = 0.0f;
    if (a->AdapterOrdinal == b->deviceType) {
        score = score + 1000.0;
    }
    if (a->DeviceType == b->adapter) {
        score = score + 100.0;
    }
    if (a->DeviceType == 1) {
        score = score + 0.10000000149011612;
    }
    int win = a->Windowed;
    if (win == b->windowed) {
        score = score + 10.0;
    }
    int back = a->AdapterFormat;
    if (back == b->backFmt) {
        score = score + 1.0;
    } else {
        double f = 0.8999999761581421 - (float)abs(GetFormatColorBits(back) - GetFormatColorBits(b->backFmt)) * 0.20000000298023224;
        float r = f > 0.0 ? f : 0.0;
        score = r + score;
    }
    if (win == 0) {
        int fmt = c->Format;
        unsigned bits = GetFormatColorBits(fmt);
        bool ok;
        if (bits >= 8) {
            ok = back == fmt;
        } else {
            ok = back == 0x15;
        }
        if (ok) {
            score = score + 0.10000000149011612;
        }
    }
    if (((b->flags & 0x80) != 0 || (b->flags & 0x40) != 0) && (a->deviceInfo->Caps.DevCaps & 0x10000) != 0) {
        score = score + 1.0;
    }
    if ((a->deviceInfo->Caps.DevCaps & 0x10000) != 0) {
        score = score + 0.10000000149011612;
    }
    bool found = false;
    unsigned n = a->adapterInfo->displayModeList.size();
    unsigned i = 0;
    if (n > 0) {
        do {
            D3DDISPLAYMODE m = a->adapterInfo->displayModeList[i];
            if (m.Format == a->AdapterFormat && m.Width == b->width && m.Height == b->height) {
                found = true;
            }
            i++;
        } while (i < n);
        if (found) {
            score = score + 1.0;
        }
    }
    int depth = a->BackBufferFormat;
    if (depth == b->depthFmt) {
        score = score + 1.0;
    } else {
        double f = 0.8999999761581421 - (float)abs(GetFormatColorBits(depth) - GetFormatColorBits(b->depthFmt)) * 0.20000000298023224;
        float r = f > 0.0 ? f : 0.0;
        score = r + score;
    }
    if (depth == a->AdapterFormat) {
        score = score + 0.10000000149011612;
    }
    n = a->multiSampleTypeList.size();
    i = 0;
    if (n > 0) {
        do {
            D3DMULTISAMPLE_TYPE t = a->multiSampleTypeList[i];
            unsigned q = a->multiSampleQualityList[i];
            if (t == b->msType && q >= (unsigned)b->msQuality) {
                score = score + 1.0;
                break;
            }
            i++;
        } while (i < n);
    }
    if (((ECBase::ECDynArray<unsigned int>&)a->depthStencilFormatList).VectorContains(b->vsync)) {
        score = score + 1.0;
    }
    found = false;
    n = a->adapterInfo->displayModeList.size();
    i = 0;
    if (n > 0) {
        do {
            D3DDISPLAYMODE m = a->adapterInfo->displayModeList[i];
            if (m.Format == a->AdapterFormat && m.RefreshRate == (unsigned)b->refresh) {
                found = true;
            }
            i++;
        } while (i < n);
        if (found) {
            score = score + 1.0;
        }
    }
    return score;
}

namespace D3DDriver {
// FUNCTION: 0x00866C30
D3DGraphicsDriverManager::~D3DGraphicsDriverManager()
{
    Shutdown();
}
}

namespace D3DDriver {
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

namespace D3DDriver {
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
