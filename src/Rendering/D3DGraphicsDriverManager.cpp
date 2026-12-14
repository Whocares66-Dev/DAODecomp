#include "PCH/GraphicsPCH.h"
#include <limits>
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DGraphicsCapabilitiesDriverManager.h"
#include "CD3DEnumeration.h"
#include "D3DAdapterInfo.h"
#include "D3DDeviceCombo.h"
#include "D3DDeviceInfo.h"
#include "Graphics/GraphicsCapabilitiesDriver.h"
#include <ddraw.h>
#include <stdlib.h>
#include <string.h>
#include <vector>
#include <d3d9.h>
#include "Graphics/GraphicsDriverManager.h"

using Graphics::DisplayModeEntry;

extern unsigned int g_multisampleLimit;
extern unsigned int g_multisampleRequest;
extern bool g_useVSync;

float DAT_00c3a0c8 = std::numeric_limits<float>::infinity();
double DAT_00c3a0c0 = std::numeric_limits<double>::infinity();

// FUNCTION: 0x00AD3B70 `dynamic initializer for 'DAT_00c3a0c8''
// FUNCTION: 0x00AD3B80 `dynamic initializer for 'DAT_00c3a0c0''

// FUNCTION: 0x00AD3B90 `dynamic initializer for 'ECBase::ECDynArray<_D3DDISPLAYMODE>::s_default''

namespace D3DDriver
{
// FUNCTION: 0x00865230
inline int GetFormatColorBits(D3DFORMAT format)
{
    switch (format)
    {
    case D3DFMT_R8G8B8:
        return 8;
    case D3DFMT_A8R8G8B8:
        return 8;
    case D3DFMT_X8R8G8B8:
        return 8;
    case D3DFMT_R5G6B5:
        return 5;
    case D3DFMT_X1R5G5B5:
        return 5;
    case D3DFMT_A1R5G5B5:
        return 5;
    case D3DFMT_A4R4G4B4:
        return 4;
    case D3DFMT_R3G3B2:
        return 2;
    case D3DFMT_A8:
        return 0;
    case D3DFMT_A8R3G3B2:
        return 2;
    case D3DFMT_X4R4G4B4:
        return 4;
    case D3DFMT_A2B10G10R10:
        return 10;
    case D3DFMT_A8B8G8R8:
        return 8;
    case D3DFMT_X8B8G8R8:
        return 0;
    case D3DFMT_G16R16:
        return 0;
    case D3DFMT_A2R10G10B10:
        return 10;
    case D3DFMT_A16B16G16R16:
        return 0x10;
    default:
        return 0;
    }
}

// FUNCTION: 0x008652B0
inline int GetFormatDepthBits(D3DFORMAT format)
{
    switch (format)
    {
    case D3DFMT_D32:
    case D3DFMT_D32F_LOCKABLE:
        return 32;
    case D3DFMT_D24S8:
    case D3DFMT_D24X8:
    case D3DFMT_D24X4S4:
    case D3DFMT_D24FS8:
        return 24;
    case D3DFMT_D16_LOCKABLE:
    case D3DFMT_D16:
        return 16;
    case D3DFMT_D15S1:
        return 15;
    default:
        return 0;
    }
}

// FUNCTION: 0x00865310
inline unsigned GetFormatStencilBits(D3DFORMAT format)
{
    switch (format)
    {
    case D3DFMT_D16_LOCKABLE:
    case D3DFMT_D32:
    case D3DFMT_D24X8:
    case D3DFMT_D16:
    case D3DFMT_D32F_LOCKABLE:
        return 0;
    case D3DFMT_D15S1:
        return 1;
    case D3DFMT_D24X4S4:
        return 4;
    case D3DFMT_D24S8:
    case D3DFMT_D24FS8:
        return 8;
    default:
        return 0;
    }
}

// FUNCTION: 0x00865370
void D3DGraphicsDriverManager::Shutdown()
{
    if (capabilitiesManager != 0)
    {
        delete capabilitiesManager;
        capabilitiesManager = 0;
    }
    DestroyDriver();
    if (direct3D9 != 0)
    {
        do
        {
        } while (direct3D9->Release() > 0);
        direct3D9 = 0;
    }
}

Graphics::GraphicsDriver *GetCurrentDriver()
{
    return Graphics::GetCurrentDriver();
}

// FUNCTION: 0x008653B0
Graphics::GraphicsDriver *D3DGraphicsDriverManager::GetCurrentDriver()
{
    return Graphics::GetCurrentDriver();
}

// From
// src/Rendering/0x008653C0_D3DDriver_D3DGraphicsDriverManager_Initialize.cpp
// FUNCTION: 0x008653C0
bool D3DGraphicsDriverManager::Initialize()
{
    direct3D9 = Direct3DCreate9(D3D_SDK_VERSION);
    if (direct3D9 == 0)
    {
        return false;
    }
    capabilitiesManager = new D3DGraphicsCapabilitiesDriverManager(direct3D9);
    initialized = true;
    return true;
}

// FUNCTION: 0x00865410
void D3DGraphicsDriverManager::ReleaseDriver()
{
    driverRefCount -= 1;
}

// FUNCTION: 0x00865420
bool D3DGraphicsDriverManager::ApplyCreationParameterDefaults(CreationParameters *defaults,
                                                              const CreationParameters *request, int *options)
{
    IDirect3D9 *d3d = direct3D9;
    memset(defaults, 0, sizeof(CreationParameters));
    if (options[0] == 0)
    {
        defaults->adapter = 0;
    }
    else
    {
        defaults->adapter = request->adapter;
    }
    if (options[1] == 0)
    {
        defaults->type = D3DDEVTYPE_HAL;
    }
    else
    {
        defaults->type = request->type;
    }
    if (options[2] == 0)
    {
        defaults->pp.Windowed = 1;
    }
    else
    {
        defaults->pp.Windowed = request->pp.Windowed;
    }
    if (options[3] == 0)
    {
        defaults->adapterFormat = D3DFMT_A8R8G8B8;
    }
    else
    {
        defaults->adapterFormat = request->adapterFormat;
    }
    if (options[4] == 0)
    {
        defaults->behavior = D3DCREATE_HARDWARE_VERTEXPROCESSING;
    }
    else
    {
        defaults->behavior = request->behavior;
    }
    if (options[5] == 0)
    {
        if (defaults->pp.Windowed != 0)
        {
            defaults->pp.BackBufferWidth = 640;
            defaults->pp.BackBufferHeight = 480;
        }
        else
        {
            D3DDISPLAYMODE mode;
            d3d->GetAdapterDisplayMode(defaults->adapter, &mode);
            defaults->pp.BackBufferWidth = mode.Width;
            defaults->pp.BackBufferHeight = mode.Height;
        }
    }
    else
    {
        defaults->pp.BackBufferWidth = request->pp.BackBufferWidth;
        defaults->pp.BackBufferHeight = request->pp.BackBufferHeight;
    }
    if (options[6] == 0)
    {
        defaults->pp.BackBufferFormat = defaults->adapterFormat;
    }
    else
    {
        defaults->pp.BackBufferFormat = request->pp.BackBufferFormat;
    }
    if (options[7] == 0)
    {
        defaults->pp.BackBufferCount = 1;
    }
    else
    {
        defaults->pp.BackBufferCount = request->pp.BackBufferCount;
    }
    if (options[8] == 0)
    {
        defaults->pp.MultiSampleQuality = 0;
    }
    else
    {
        defaults->pp.MultiSampleQuality = request->pp.MultiSampleQuality;
    }
    if (options[9] == 0)
    {
        defaults->pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
    }
    else
    {
        defaults->pp.SwapEffect = request->pp.SwapEffect;
    }
    if (options[10] == 0 && options[11] == 0)
    {
        defaults->pp.EnableAutoDepthStencil = 1;
        unsigned colorBits = GetFormatColorBits(defaults->pp.BackBufferFormat);
        defaults->pp.AutoDepthStencilFormat = colorBits < 8 ? D3DFMT_D16 : D3DFMT_D24S8;
    }
    else
    {
        defaults->pp.EnableAutoDepthStencil = request->pp.EnableAutoDepthStencil;
        defaults->pp.AutoDepthStencilFormat = request->pp.AutoDepthStencilFormat;
    }
    if (options[12] == 0)
    {
        defaults->pp.Flags = 0;
    }
    else
    {
        defaults->pp.Flags = request->pp.Flags;
    }
    if (options[13] == 0)
    {
        defaults->pp.FullScreen_RefreshRateInHz = 0;
    }
    else
    {
        defaults->pp.FullScreen_RefreshRateInHz = request->pp.FullScreen_RefreshRateInHz;
    }
    return true;
}

// FUNCTION: 0x008655B0
bool __stdcall IsShaderModel2Capable(IDirect3D9 *d3d, D3DCAPS9 *caps, D3DFORMAT adapterFormat,
                                     D3DFORMAT backBufferFormat, bool windowed)
{
    if (caps->VertexShaderVersion < D3DVS_VERSION(2, 0))
        return false;
    if (caps->PixelShaderVersion < D3DPS_VERSION(2, 0))
        return false;
    if (caps->PS20Caps.NumInstructionSlots < 0x80)
        return false;
    d3d->CheckDeviceFormat(caps->AdapterOrdinal, caps->DeviceType, adapterFormat,
                           D3DUSAGE_QUERY_POSTPIXELSHADER_BLENDING, D3DRTYPE_TEXTURE, backBufferFormat);
    return true;
}

// FUNCTION: 0x00865610
void __stdcall ChooseBehaviorFlags(CreationParameters *out, D3DCAPS9 *src)
{
    if ((src->DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT) == 0 || src->VertexShaderVersion < D3DVS_VERSION(1, 1))
        out->behavior = D3DCREATE_SOFTWARE_VERTEXPROCESSING;
    else
        out->behavior = D3DCREATE_HARDWARE_VERTEXPROCESSING;
    if ((src->DevCaps & D3DDEVCAPS_PUREDEVICE) != 0 && (out->behavior & D3DCREATE_SOFTWARE_VERTEXPROCESSING) != 0)
        out->behavior |= D3DCREATE_PUREDEVICE;
}

// From
// src/Rendering/0x00865660_D3DDriver_D3DGraphicsDriverManager_QueryVideoMemory.cpp
// FUNCTION: 0x00865660
void D3DGraphicsDriverManager::QueryVideoMemory()
{
    videoMemoryMiB = 0;
    IDirectDraw7 *ddRaw = 0;
    DWORD total;
    DWORD freeMem;
    HMODULE module = LoadLibraryW(L"ddraw.dll");
    if (module != 0)
    {
        FARPROC createEx = GetProcAddress(module, "DirectDrawCreateEx");
        if (createEx != 0)
        {
            FARPROC enumEx = GetProcAddress(module, "DirectDrawEnumerateExA");
            if (enumEx != 0)
            {
                typedef HRESULT(WINAPI * CreateEx)(GUID *, IDirectDraw7 **, REFIID, IUnknown *);
                CreateEx directDrawCreateEx = reinterpret_cast<CreateEx>(createEx);
                if (SUCCEEDED(directDrawCreateEx(0, &ddRaw, IID_IDirectDraw7, 0)))
                {
                    ddRaw->SetCooperativeLevel(0, DDSCL_NORMAL);
                    total = 0;

                    unsigned int best = 0xffffffff;
                    DDSCAPS2 caps;
                    ZeroMemory(&caps, sizeof(caps));
                    caps.dwCaps = DDSCAPS_PRIMARYSURFACE | DDSCAPS_VIDEOMEMORY;
                    ddRaw->GetAvailableVidMem(&caps, &total, &freeMem);
                    if (total > 0 && total < best)
                        best = total;

                    caps.dwCaps = DDSCAPS_LOCALVIDMEM | DDSCAPS_VIDEOMEMORY | DDSCAPS_3DDEVICE | DDSCAPS_TEXTURE;
                    ddRaw->GetAvailableVidMem(&caps, &total, &freeMem);
                    if (total > 0 && total < best)
                        best = total;

                    caps.dwCaps = DDSCAPS_LOCALVIDMEM | DDSCAPS_VIDEOMEMORY | DDSCAPS_TEXTURE;
                    ddRaw->GetAvailableVidMem(&caps, &total, &freeMem);
                    if (total > 0 && total < best)
                        best = total;

                    caps.dwCaps = DDSCAPS_LOCALVIDMEM | DDSCAPS_VIDEOMEMORY | DDSCAPS_OFFSCREENPLAIN;
                    ddRaw->GetAvailableVidMem(&caps, &total, &freeMem);
                    if (total > 0 && total < best)
                        best = total;

                    unsigned int rounded;
                    if (best == 0xffffffff)
                    {
                        rounded = 0;
                    }
                    else if (best <= 0x1000000)
                    {
                        rounded = (best + 0x7fffff) & 0xff800000;
                    }
                    else if (best <= 0x4000000)
                    {
                        rounded = (best + 0x1ffffff) & 0xfe000000;
                    }
                    else
                    {
                        rounded = (best + 0x3ffffff) & 0xfc000000;
                    }
                    videoMemoryMiB = rounded >> 20;

                    ddRaw->Release();
                }
            }
        }
    }
}

// FUNCTION: 0x00865830
void D3DGraphicsDriverManager::DestroyDriver()
{
    delete driver;
    driver = 0;
}

// FUNCTION: 0x00865850 IExternalDeviceCaps::~IExternalDeviceCaps

// FUNCTION: 0x00865860
D3DGraphicsDriver *D3DGraphicsDriverManager::AcquireGraphicsDriver(HWND hwnd, unsigned int *width, unsigned int *height,
                                                                   unsigned char samples, bool windowed, bool depth,
                                                                   unsigned char stencil, bool useHAL, int p9, int p10)
{
    if (driver)
    {
        ++driverRefCount;
        return driver;
    }
    GetEnumeration(true);
    int options[15];
    options[0] = 2;
    options[1] = 2;
    options[2] = 2;
    options[3] = 0;
    options[4] = 0;
    options[5] = windowed ? 1 : 2;
    options[6] = 2;
    options[7] = 0;
    options[8] = 2;
    options[9] = 2;
    options[10] = (stencil || depth) ? 2 : 0;
    options[11] = 2;
    options[12] = 0;
    options[13] = 0;
    options[14] = 2;
    CreationParameters cp;
    memset(&cp, 0, sizeof(cp));
    cp.pp.Windowed = windowed;
    cp.pp.BackBufferWidth = *width;
    cp.adapter = 0;
    cp.pp.BackBufferHeight = *height;
    cp.type = useHAL ? D3DDEVTYPE_HAL : D3DDEVTYPE_REF;
    cp.pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
    cp.pp.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
    if (depth)
    {
        if (stencil)
        {
            cp.pp.EnableAutoDepthStencil = TRUE;
            cp.pp.AutoDepthStencilFormat = D3DFMT_D24S8;
        }
        else
        {
            cp.pp.EnableAutoDepthStencil = TRUE;
            cp.pp.AutoDepthStencilFormat = D3DFMT_D32;
        }
    }
    else
        cp.pp.EnableAutoDepthStencil = FALSE;
    cp.pp.BackBufferFormat = D3DFMT_A8R8G8B8;
    if (!FindBestCreationParameters(&cp, &cp, options, hwnd, 0, false))
        return 0;
    IDirect3D9 *d3d = direct3D9;
    bool special = false;
    if (cp.type != D3DDEVTYPE_NULLREF)
    {
        D3DCAPS9 caps;
        d3d->GetDeviceCaps(cp.adapter, cp.type, &caps);
        ChooseBehaviorFlags(&cp, &caps);
    }
    else
    {
        cp.behavior |= D3DCREATE_HARDWARE_VERTEXPROCESSING;
        special = true;
        memset(&cp.pp, 0, sizeof(cp.pp));
        cp.pp.SwapEffect = D3DSWAPEFFECT_COPY;
    }
    cp.behavior |= D3DCREATE_MULTITHREADED;
    D3DGraphicsDriver *p = new D3DGraphicsDriver(&cp, windowed, this, hwnd);
    if (!ResetDevice(hwnd, &cp, p, false) && !special)
    {
        delete p;
        return 0;
    }
    p->QueryTextureFilterSupport();
    driver = p;
    driverRefCount = 1;
    if (p)
    {
        p->ApplyWindowStyle();
        p->UpdateAspectCorrection();
    }
    return p;
}

// FUNCTION: 0x00865B00
CD3DEnumeration *D3DGraphicsDriverManager::GetEnumeration(bool rebuild)
{
    CD3DEnumeration *p = enumeration;
    if (p == 0)
    {
        CD3DEnumeration *g = CD3DEnumeration::Get();
        enumeration = g;
        p = g;
    }
    else if (!rebuild)
    {
        return p;
    }
    p->EnumerateAdapters(direct3D9, IsShaderModel2Capable);
    return p;
}

// FUNCTION: 0x00865B40
IDirect3DDevice9 *D3DGraphicsDriverManager::ResetDevice(HWND hwnd, CreationParameters *src, D3DGraphicsDriver *dev,
                                                        bool flag)
{
    CreationParameters *p = new CreationParameters;
    *p = *src;
    unsigned ms = g_multisampleLimit;
    if (!(g_multisampleLimit < g_multisampleRequest))
        ms = g_multisampleRequest;
    p->pp.MultiSampleType = static_cast<D3DMULTISAMPLE_TYPE>(ms);
    if (p->pp.MultiSampleType > D3DMULTISAMPLE_NONE)
        p->pp.Flags &= ~D3DPRESENTFLAG_LOCKABLE_BACKBUFFER;
    p->pp.PresentationInterval = g_useVSync ? D3DPRESENT_INTERVAL_DEFAULT : D3DPRESENT_INTERVAL_IMMEDIATE;
    IDirect3DDevice9 *result = 0;
    if (p->pp.Windowed != 0)
    {
        if (p->pp.BackBufferWidth < 200)
            p->pp.BackBufferWidth = 200;
        if (p->pp.BackBufferHeight < 200)
            p->pp.BackBufferHeight = 200;
        RECT client = dev->windowedRect;
        RECT window = dev->initialWindowRect;
        SetRect(&client, 0, 0, p->pp.BackBufferWidth, p->pp.BackBufferHeight);
        SetRect(&window, 0, 0, p->pp.BackBufferWidth, p->pp.BackBufferHeight);
        AdjustWindowRectEx(&window, dev->windowStyle, FALSE, WS_EX_APPWINDOW);
        dev->windowedRect = client;
        dev->initialWindowRect = window;
    }
    if (!flag && dev->device != 0 && !dev->HasDisplaySettingsChanged(p))
    {
        char c = dev->SetDisplaySettings(p);
        if (c == 1)
            c = dev->ResetDevice();
        if (c == 0)
            dev->SetResetFailed(1);
        result = dev->device;
    }
    else
    {
        if (dev->device != 0)
            dev->ReleaseResetables(0);
        D3DDEVTYPE deviceType = p->type;
        IDirect3D9 *d3d = this->direct3D9;
        UINT adapter = p->adapter;
        if (deviceType != D3DDEVTYPE_NULLREF || p->pp.BackBufferWidth != 0 || p->pp.BackBufferHeight != 0)
            d3d->CreateDevice(adapter, deviceType, hwnd, p->behavior, &p->pp, &result);
        if (result != 0)
        {
            this->QueryVideoMemory();
            this->presentation = p->pp;
            this->deviceWindow = hwnd;
            dev->SetDevice(result);
            dev->SetDisplaySettings(p);
            dev->RestoreResetables();
        }
        else
        {
            return 0;
        }
    }
    if (p->pp.Windowed != 0)
    {
        RECT rc = dev->initialWindowRect;
        WINDOWINFO wi;
        memset(&wi, 0, sizeof(wi));
        wi.cbSize = sizeof(wi);
        GetWindowInfo(hwnd, &wi);
        SetWindowPos(hwnd, HWND_NOTOPMOST, wi.rcWindow.left, wi.rcWindow.top, rc.right - rc.left, rc.bottom - rc.top,
                     SWP_ASYNCWINDOWPOS);
    }
    else
    {
        RECT full;
        SetRect(&full, 0, 0, p->pp.BackBufferWidth, p->pp.BackBufferHeight);
        dev->fullscreenRect = full;
    }
    delete p;
    return result;
}

// FUNCTION: 0x00865F20
bool D3DGraphicsDriverManager::FindBestCreationParameters(CreationParameters *output, const CreationParameters *request,
                                                          int *options, HWND hwnd, D3DGraphicsDriver *device, bool test)
{
    CD3DEnumeration *en = GetEnumeration(false);
    CreationParameters defaults;
    D3DCAPS9 caps;
    CreationParameters result;
    D3DDISPLAYMODE mode;
    IDirect3D9 *d3d = direct3D9;
    ApplyCreationParameterDefaults(&defaults, request, options);
    float bestScore = -1.0f;
    D3DDeviceCombo *best = 0;
    ECBase::ECDynArray<D3DAdapterInfo *> *adapters = en->GetAdapterInfoList();
    unsigned count = adapters->size();
    unsigned i = 0;
    if (i >= count)
        return false;
    do
    {
        D3DAdapterInfo *adapter = (*adapters)[i];
        d3d->GetAdapterDisplayMode(adapter->AdapterOrdinal, &mode);
        unsigned j;
        unsigned dc = adapter->deviceInfoList.size();
        j = 0;
        if (j < dc)
            do
            {
                D3DDeviceInfo *dev = adapter->deviceInfoList[j];
                unsigned cc = dev->combos.size();
                unsigned k = 0;
                if (k < cc)
                    do
                    {
                        D3DDeviceCombo *combo = dev->combos[k];
                        if (!combo->Windowed || combo->AdapterFormat == mode.Format)
                        {
                            d3d->GetDeviceCaps(i, combo->DeviceType, &caps);
                            if (en->confirmDevice(d3d, &caps, combo->AdapterFormat, combo->BackBufferFormat,
                                                  combo->Windowed != 0) &&
                                ModeSatisfiesRequest(combo, request, options))
                            {
                                float score = ScoreModeAgainstRequest(combo, &defaults, &mode);
                                if (score > bestScore)
                                {
                                    best = combo;
                                    bestScore = score;
                                    bestAdapterIndex = i;
                                    bestDeviceIndex = j;
                                    bestComboIndex = k;
                                }
                            }
                        }
                    } while (++k < cc);
            } while (++j < dc);
    } while (++i < count);
    if (best && best->DeviceType == D3DDEVTYPE_HAL)
    {
        FitCreationParametersToMode(&result, best, request, options, hwnd);
        *output = result;
        if (device && test)
            return ResetDevice(hwnd, output, device, false) ? true : false;
        return true;
    }
    return false;
}

// FUNCTION: 0x00866250
bool D3DGraphicsDriverManager::FindClosestDisplayResolution(D3DDeviceCombo *combo, D3DDISPLAYMODE wanted,
                                                            D3DDISPLAYMODE *out)
{
    D3DDISPLAYMODE best;
    ZeroMemory(&best, sizeof(best));
    ECBase::ECDynArray<D3DDISPLAYMODE> *v = &combo->adapterInfo->displayModeList;
    int bestDist = 100000;
    unsigned int count = v->size();
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            D3DDISPLAYMODE *e = &(*v)[i];
            D3DDISPLAYMODE cur = *e;
            if (cur.Format == combo->AdapterFormat)
            {
                int d =
                    abs(static_cast<int>(cur.Width - wanted.Width)) + abs(static_cast<int>(cur.Height - wanted.Height));
                if (d < bestDist)
                {
                    best = *e;
                    bestDist = d;
                    if (d == 0)
                        break;
                }
            }
            ++i;
        } while (i < count);
    }
    if (best.Width == 0)
    {
        *out = wanted;
        return false;
    }
    *out = best;
    return true;
}

// FUNCTION: 0x008663A0 ECBase::ECDynArray<enum _D3DFORMAT>::VectorContains

// FUNCTION: 0x00866410
float D3DGraphicsDriverManager::ScoreModeAgainstRequest(D3DDeviceCombo *a, const CreationParameters *b,
                                                        D3DDISPLAYMODE *c)
{
    float score = 0.0f;
    if (a->AdapterOrdinal == b->adapter)
    {
        score += 1000.0f;
    }
    if (a->DeviceType == b->type)
    {
        score += 100.0f;
    }
    if (a->DeviceType == D3DDEVTYPE_HAL)
    {
        score += 0.1f;
    }
    BOOL win = a->Windowed;
    if (win == b->pp.Windowed)
    {
        score += 10.0f;
    }
    D3DFORMAT adapterFormat = a->AdapterFormat;
    if (adapterFormat == b->adapterFormat)
    {
        score += 1.0f;
    }
    else
    {
        double f = 0.9f - abs(GetFormatColorBits(adapterFormat) - GetFormatColorBits(b->adapterFormat)) * 0.2f;
        float r = f > 0.0f ? f : 0.0f;
        score = r + score;
    }
    if (win == 0)
    {
        D3DFORMAT fmt = c->Format;
        unsigned bits = GetFormatColorBits(fmt);
        bool ok;
        if (bits >= 8)
        {
            ok = adapterFormat == fmt;
        }
        else
        {
            ok = adapterFormat == D3DFMT_A8R8G8B8;
        }
        if (ok)
        {
            score += 0.1f;
        }
    }
    if (((b->behavior & D3DCREATE_MIXED_VERTEXPROCESSING) != 0 ||
         (b->behavior & D3DCREATE_HARDWARE_VERTEXPROCESSING) != 0) &&
        (a->deviceInfo->Caps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT) != 0)
    {
        score += 1.0f;
    }
    if ((a->deviceInfo->Caps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT) != 0)
    {
        score += 0.1f;
    }
    bool found = false;
    unsigned n = a->adapterInfo->displayModeList.size();
    unsigned i = 0;
    if (n > 0)
    {
        do
        {
            D3DDISPLAYMODE m = a->adapterInfo->displayModeList[i];
            if (m.Format == a->AdapterFormat && m.Width == b->pp.BackBufferWidth && m.Height == b->pp.BackBufferHeight)
            {
                found = true;
            }
            i++;
        } while (i < n);
        if (found)
        {
            score += 1.0f;
        }
    }
    D3DFORMAT backBufferFormat = a->BackBufferFormat;
    if (backBufferFormat == b->pp.BackBufferFormat)
    {
        score += 1.0f;
    }
    else
    {
        double f = 0.9f - abs(GetFormatColorBits(backBufferFormat) - GetFormatColorBits(b->pp.BackBufferFormat)) * 0.2f;
        float r = f > 0.0f ? f : 0.0f;
        score = r + score;
    }
    if (backBufferFormat == a->AdapterFormat)
    {
        score += 0.1f;
    }
    n = a->multiSampleTypeList.size();
    i = 0;
    if (n > 0)
    {
        do
        {
            D3DMULTISAMPLE_TYPE t = a->multiSampleTypeList[i];
            UINT q = a->multiSampleQualityList[i];
            if (t == b->pp.MultiSampleType && q >= b->pp.MultiSampleQuality)
            {
                score += 1.0f;
                break;
            }
            i++;
        } while (i < n);
    }
    if (a->depthStencilFormatList.VectorContains(b->pp.AutoDepthStencilFormat))
    {
        score += 1.0f;
    }
    found = false;
    n = a->adapterInfo->displayModeList.size();
    i = 0;
    if (n > 0)
    {
        do
        {
            D3DDISPLAYMODE m = a->adapterInfo->displayModeList[i];
            if (m.Format == a->AdapterFormat && m.RefreshRate == (b->pp.FullScreen_RefreshRateInHz))
            {
                found = true;
            }
            i++;
        } while (i < n);
        if (found)
        {
            score += 1.0f;
        }
    }
    return score;
}
// From src/Rendering/0x008667D0_D3DDriver_D3DGraphicsDriverManager_ModeSatisfiesRequest.cpp
// FUNCTION: 0x008667D0
bool D3DGraphicsDriverManager::ModeSatisfiesRequest(D3DDeviceCombo *combo, const CreationParameters *request,
                                                    int *options)
{
    if (options[0] == 1 && combo->AdapterOrdinal != request->adapter)
        return false;
    if (options[1] == 1 && combo->DeviceType != request->type)
        return false;
    if (options[2] == 1 && combo->Windowed != request->pp.Windowed)
        return false;
    if (options[3] == 1 && combo->AdapterFormat != request->adapterFormat)
        return false;
    if (options[4] == 1 && (request->behavior & D3DCREATE_HARDWARE_VERTEXPROCESSING) &&
        !(combo->deviceInfo->Caps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT))
        return false;
    if (options[5] == 1 && request->pp.Windowed == 0)
    {
        bool found = false;
        unsigned count = combo->adapterInfo->displayModeList.InlineSize();
        for (unsigned i = 0; i < count; ++i)
        {
            D3DDISPLAYMODE m = combo->adapterInfo->displayModeList[i];
            if (m.Format == combo->AdapterFormat && m.Width == request->pp.BackBufferWidth &&
                m.Height == request->pp.BackBufferHeight)
            {
                found = true;
                break;
            }
        }
        if (!found)
            return false;
    }
    if (options[6] == 1 && combo->BackBufferFormat != request->pp.BackBufferFormat)
        return false;
    if (options[8] == 1)
    {
        bool found = false;
        unsigned count = combo->multiSampleTypeList.InlineSize();
        for (unsigned i = 0; i < count; ++i)
        {
            D3DMULTISAMPLE_TYPE sample = combo->multiSampleTypeList[i];
            unsigned quality = combo->multiSampleQualityList[i];
            if (sample == request->pp.MultiSampleType && quality >= request->pp.MultiSampleQuality)
            {
                found = true;
                break;
            }
        }
        if (!found)
            return false;
    }
    if (options[10] == 1 && options[11] == 1 && request->pp.AutoDepthStencilFormat &&
        combo->depthStencilFormatList.VectorContains(request->pp.AutoDepthStencilFormat))
        return false;
    if (options[10] == 1 && request->pp.AutoDepthStencilFormat)
    {
        bool found = false;
        int bits = GetFormatDepthBits(request->pp.AutoDepthStencilFormat);
        unsigned count = combo->depthStencilFormatList.InlineSize();
        unsigned i = 0;
        if (count > 0)
        {
            do
            {
                if (GetFormatDepthBits(combo->depthStencilFormatList[i]) - bits == 0)
                    found = true;
                ++i;
            } while (i < count);
        }
        if (!found)
            return false;
    }
    if (options[11] == 1 && request->pp.AutoDepthStencilFormat)
    {
        bool found = false;
        unsigned bits = GetFormatStencilBits(request->pp.AutoDepthStencilFormat);
        unsigned count = combo->depthStencilFormatList.InlineSize();
        unsigned i = 0;
        if (count > 0)
        {
            do
            {
                if (GetFormatStencilBits(combo->depthStencilFormatList[i]) - bits == 0)
                    found = true;
                ++i;
            } while (i < count);
        }
        if (!found)
            return false;
    }
    if (options[13] == 1)
    {
        unsigned count = combo->adapterInfo->displayModeList.InlineSize();
        unsigned i = 0;
        if (count > 0)
        {
            do
            {
                D3DDISPLAYMODE m = combo->adapterInfo->displayModeList[i];
                if (m.Format == combo->AdapterFormat && m.RefreshRate == request->pp.FullScreen_RefreshRateInHz)
                    return true;
                ++i;
            } while (i < count);
        }
        return false;
    }
    return true;
}

} // namespace D3DDriver

// FUNCTION: 0x00866BC0 Graphics::GraphicsDriverManager::~GraphicsDriverManager
inline Graphics::GraphicsDriverManager::~GraphicsDriverManager()
{
}

namespace D3DDriver
{
// FUNCTION: 0x00866C30
D3DGraphicsDriverManager::~D3DGraphicsDriverManager()
{
    Shutdown();
}

// FUNCTION: 0x00866E00
bool D3DGraphicsDriverManager::FitCreationParametersToMode(CreationParameters *output, D3DDeviceCombo *combo,
                                                           const CreationParameters *request, int *options, HWND hwnd)
{
    D3DDISPLAYMODE desktop;
    direct3D9->GetAdapterDisplayMode(combo->AdapterOrdinal, &desktop);

    // The options array specifies whether to use a default (0), preserve the request (1),
    // or choose the closest supported setting (2).
    DWORD flags;
    if (options[4] == 1)
        flags = request->behavior;
    else if (options[4] == 0)
    {
        flags = (combo->deviceInfo->Caps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT)
                    ? D3DCREATE_HARDWARE_VERTEXPROCESSING
                    : D3DCREATE_SOFTWARE_VERTEXPROCESSING;
    }
    else
    {
        flags = request->behavior;
        int hardwareTransform = combo->deviceInfo->Caps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT;
        if (!hardwareTransform && (flags & (D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_MIXED_VERTEXPROCESSING)))
            flags = D3DCREATE_SOFTWARE_VERTEXPROCESSING;
        if (!(flags & (D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_MIXED_VERTEXPROCESSING |
                       D3DCREATE_SOFTWARE_VERTEXPROCESSING)))
        {
            if (hardwareTransform)
                flags |= D3DCREATE_HARDWARE_VERTEXPROCESSING;
            else
                flags |= D3DCREATE_SOFTWARE_VERTEXPROCESSING;
        }
    }

    D3DDISPLAYMODE selectedMode;
    if (options[5] == 1)
    {
        selectedMode.Width = request->pp.BackBufferWidth;
        selectedMode.Height = request->pp.BackBufferHeight;
    }
    else
    {
        D3DDISPLAYMODE desiredMode;
        if (options[5] == 2 && request && request->pp.BackBufferWidth)
        {
            desiredMode.Width = request->pp.BackBufferWidth;
            desiredMode.Height = request->pp.BackBufferHeight;
        }
        else if (combo->Windowed)
        {
            desiredMode.Width = 640;
            desiredMode.Height = 480;
        }
        else
        {
            desiredMode.Width = desktop.Width;
            desiredMode.Height = desktop.Height;
        }
        FindClosestDisplayResolution(combo, desiredMode, &selectedMode);
    }

    unsigned buffers;
    if (options[7] == 1)
        buffers = request->pp.BackBufferCount;
    else if (!options[7])
        buffers = 1;
    else
    {
        buffers = request->pp.BackBufferCount;
        if (buffers > 3)
            buffers = 3;
        else if (buffers < 1)
            buffers = 1;
    }

    D3DSWAPEFFECT swap;
    if (options[9] == 1)
        swap = request->pp.SwapEffect;
    else if (!options[9])
        swap = D3DSWAPEFFECT_DISCARD;
    else
    {
        swap = request->pp.SwapEffect;
        if (swap != D3DSWAPEFFECT_DISCARD && swap != D3DSWAPEFFECT_FLIP && swap != D3DSWAPEFFECT_COPY)
            swap = D3DSWAPEFFECT_DISCARD;
    }

    D3DMULTISAMPLE_TYPE samples;
    unsigned quality;
    if (!combo->multiSampleTypeList.IsEmpty())
    {
        const D3DMULTISAMPLE_TYPE limit = combo->multiSampleTypeList[combo->multiSampleTypeList.size() - 1];
        g_multisampleLimit = limit;
        if (request->pp.MultiSampleType > limit)
        {
            quality = 0;
            samples = limit;
        }
        else
        {
            samples = request->pp.MultiSampleType;
            unsigned maxQuality = 0;
            const unsigned sampleCount = combo->multiSampleTypeList.size();
            for (unsigned i = 0; i < sampleCount; ++i)
            {
                if (combo->multiSampleTypeList[i] == samples)
                {
                    maxQuality = combo->multiSampleQualityList[i];
                    break;
                }
            }
            if (request->pp.MultiSampleQuality > maxQuality)
                quality = maxQuality;
            else
                quality = request->pp.MultiSampleQuality;
        }
    }
    else
    {
        g_multisampleLimit = 0;
        quality = 0;
        samples = D3DMULTISAMPLE_NONE;
    }

    // Rank each depth-stencil format by its depth error, then add its stencil penalty.
    std::vector<int> scores;
    scores.reserve(combo->depthStencilFormatList.size());
    int colorBits = GetFormatColorBits(combo->BackBufferFormat);
    D3DFORMAT selectedFormat;
    int requestedDepth = 0;
    if (request)
        requestedDepth = GetFormatDepthBits(request->pp.AutoDepthStencilFormat);
    BOOL enabled;
    if (request->pp.EnableAutoDepthStencil == 1)
    {
        ECBase::ECDynArray<D3DFORMAT> &formats = combo->depthStencilFormatList;
        unsigned formatCount = formats.size();
        for (unsigned i = 0; i < formatCount; ++i)
        {
            int bits = GetFormatDepthBits(formats[i]);
            int score;
            if (options[10] == 1)
                score = (bits - requestedDepth != 0) ? 10000 : 0;
            else if (options[10] == 0)
                score = abs(bits - colorBits * 4);
            else
                score = abs(bits - requestedDepth);
            scores.push_back(score);
        }
        int stencil = GetFormatStencilBits(request->pp.AutoDepthStencilFormat);
        unsigned stencilCount = formats.size();
        for (unsigned i = 0; i < stencilCount; ++i)
        {
            D3DFORMAT depthFormat = formats[i];
            int score = scores[i];
            int bits = GetFormatStencilBits(depthFormat);
            if (options[11] == 1)
            {
                if (bits != stencil)
                    score += 10000;
            }
            else if (options[11] != 0)
                score += abs(bits - stencil);
            scores[i] = score;
        }
        int best = -1, score = 100000;
        unsigned candidateCount = formats.size();
        for (unsigned i = 0; i < candidateCount; ++i)
        {
            int value = scores[i];
            if (value < score)
            {
                score = value;
                best = i;
            }
        }
        if (best >= 0)
        {
            selectedFormat = formats[best];
            enabled = 1;
        }
        else
        {
            selectedFormat = D3DFMT_UNKNOWN;
            enabled = 0;
        }
    }
    else
    {
        enabled = 0;
        selectedFormat = D3DFMT_UNKNOWN;
    }

    int present;
    if (options[12] == 1)
        present = request->pp.Flags;
    else if (options[12] == 0)
        present = 0;
    else
        present = request->pp.Flags;
    if (combo->Windowed)
        selectedMode.RefreshRate = 0;
    else
    {
        if (options[13] == 1)
            selectedMode.RefreshRate = request->pp.FullScreen_RefreshRateInHz;
        else
        {
            unsigned targetRefresh;
            if (options[13] == 2)
                targetRefresh = request->pp.FullScreen_RefreshRateInHz;
            else
                targetRefresh = desktop.RefreshRate;
            selectedMode.RefreshRate = 0;
            if (targetRefresh)
            {
                int best = 100000;
                ECBase::ECDynArray<D3DDISPLAYMODE> &modes = combo->adapterInfo->displayModeList;
                unsigned modeCount = modes.size();
                for (unsigned i = 0; i < modeCount; ++i)
                {
                    D3DDISPLAYMODE mode = modes[i];
                    if (mode.Format == combo->AdapterFormat && mode.Height == selectedMode.Height &&
                        mode.Width == selectedMode.Width)
                    {
                        int diff = abs(static_cast<int>(mode.RefreshRate - targetRefresh));
                        if (diff < best)
                        {
                            selectedMode.RefreshRate = mode.RefreshRate;
                            best = diff;
                            if (!diff)
                                break;
                        }
                    }
                }
            }
        }
    }

    memset(output, 0, sizeof(*output));
    output->adapter = combo->AdapterOrdinal;
    output->type = combo->DeviceType;
    output->adapterFormat = combo->AdapterFormat;
    output->behavior = flags;
    output->pp.BackBufferWidth = selectedMode.Width;
    output->pp.BackBufferHeight = selectedMode.Height;
    output->pp.BackBufferFormat = combo->BackBufferFormat;
    output->pp.BackBufferCount = buffers;
    output->pp.MultiSampleType = samples;
    output->pp.MultiSampleQuality = quality;
    output->pp.SwapEffect = swap;
    output->pp.hDeviceWindow = hwnd;
    output->pp.Windowed = combo->Windowed;
    output->pp.EnableAutoDepthStencil = enabled;
    output->pp.AutoDepthStencilFormat = selectedFormat;
    output->pp.Flags = present;
    output->pp.FullScreen_RefreshRateInHz = selectedMode.RefreshRate;
    return true;
}

} // namespace D3DDriver

// FUNCTION: 0x00867670 ECBase::ECDynArray<enum _D3DMULTISAMPLE_TYPE>::ECDynArray
// FUNCTION: 0x008676D0 ECBase::ECDynArray<Graphics::DisplayModeEntry>::ECDynArray
// FUNCTION: 0x00867740 ECBase::ECDynArray<Graphics::DisplayModeEntry>::Clear

namespace Graphics
{
// FUNCTION: 0x00867830
ExternalDeviceCaps::ExternalDeviceCaps() : multisampleTypes(0), displayModes(0)
{
}

} // namespace Graphics

namespace D3DDriver
{
// From
// src/Rendering/0x008678A0_D3DDriver_D3DGraphicsDriverManager_D3DGraphicsDriverManager.cpp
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

// FUNCTION: 0x008678E0
Graphics::ExternalDeviceCaps *D3DGraphicsDriverManager::BuildExternalDeviceCaps()
{
    Graphics::ExternalDeviceCaps *c = &caps;
    c->multisampleTypes.Clear(false);
    c->displayModes.Clear(false);
    c->maxAnisotropy = 0;
    caps.maxAnisotropy = driver->GetCapabilities()->GetMaxAnisotropy();
    if (enumeration != 0)
    {
        for (unsigned ai = 0; ai < enumeration->adapterInfoList.size(); ai++)
        {
            CreationParameters *settings = driver->parameterCopy;
            if (settings->adapter == enumeration->adapterInfoList[ai]->AdapterOrdinal)
            {
                unsigned n = enumeration->adapterInfoList[ai]->displayModeList.size();
                for (unsigned j = 0; j < n; j++)
                {
                    DisplayModeEntry b;
                    b.width = enumeration->adapterInfoList[ai]->displayModeList[j].Width;
                    b.height = enumeration->adapterInfoList[ai]->displayModeList[j].Height;
                    b.refreshRate = enumeration->adapterInfoList[ai]->displayModeList[j].RefreshRate;
                    caps.displayModes.push_back(b);
                }
            }
        }
        ECBase::ECDynArray<D3DMULTISAMPLE_TYPE> ms(enumeration->adapterInfoList[bestAdapterIndex]
                                                       ->deviceInfoList[bestDeviceIndex]
                                                       ->combos[bestComboIndex]
                                                       ->multiSampleTypeList);
        for (unsigned i = 0; i < ms.size(); i++)
        {
            switch (ms[i])
            {
            case D3DMULTISAMPLE_NONE:
                caps.multisampleTypes.push_back(Graphics::Multisample_None);
                break;
            case D3DMULTISAMPLE_2_SAMPLES:
                caps.multisampleTypes.push_back(Graphics::Multisample_2x);
                break;
            case D3DMULTISAMPLE_3_SAMPLES:
                caps.multisampleTypes.push_back(Graphics::Multisample_3x);
                break;
            case D3DMULTISAMPLE_4_SAMPLES:
                caps.multisampleTypes.push_back(Graphics::Multisample_4x);
                break;
            case D3DMULTISAMPLE_5_SAMPLES:
                caps.multisampleTypes.push_back(Graphics::Multisample_5x);
                break;
            case D3DMULTISAMPLE_6_SAMPLES:
                caps.multisampleTypes.push_back(Graphics::Multisample_6x);
                break;
            case D3DMULTISAMPLE_7_SAMPLES:
                caps.multisampleTypes.push_back(Graphics::Multisample_7x);
                break;
            case D3DMULTISAMPLE_8_SAMPLES:
                caps.multisampleTypes.push_back(Graphics::Multisample_8x);
                break;
            case D3DMULTISAMPLE_9_SAMPLES:
                caps.multisampleTypes.push_back(Graphics::Multisample_9x);
                break;
            case D3DMULTISAMPLE_10_SAMPLES:
                caps.multisampleTypes.push_back(Graphics::Multisample_10x);
                break;
            case D3DMULTISAMPLE_11_SAMPLES:
                caps.multisampleTypes.push_back(Graphics::Multisample_11x);
                break;
            case D3DMULTISAMPLE_12_SAMPLES:
                caps.multisampleTypes.push_back(Graphics::Multisample_12x);
                break;
            case D3DMULTISAMPLE_13_SAMPLES:
                caps.multisampleTypes.push_back(Graphics::Multisample_13x);
                break;
            case D3DMULTISAMPLE_14_SAMPLES:
                caps.multisampleTypes.push_back(Graphics::Multisample_14x);
                break;
            case D3DMULTISAMPLE_15_SAMPLES:
                caps.multisampleTypes.push_back(Graphics::Multisample_15x);
                break;
            case D3DMULTISAMPLE_16_SAMPLES:
                caps.multisampleTypes.push_back(Graphics::Multisample_16x);
                break;
            }
        }
    }
    return c;
}

// From src/Rendering/0x00867E30_D3DDriver_D3DGraphicsDriverManager_Get.cpp
// FUNCTION: 0x00867E30
D3DGraphicsDriverManager *D3DGraphicsDriverManager::Get()
{
    static D3DGraphicsDriverManager s_instance;
    if (!s_instance.initialized)
    {
        if (!s_instance.Initialize())
        {
            return 0;
        }
    }
    return &s_instance;
}

} // namespace D3DDriver
unsigned int D3DDriver::D3DGraphicsDriverManager::vf24()
{
    return videoMemoryMiB;
}

// folded in the exe with Stub::ReturnTrue (0x004137C0)
bool D3DDriver::D3DGraphicsCapabilitiesDriverManager::vf04()
{
    return true;
}

// folded in the exe with 0x004431A0
Graphics::GraphicsCapabilitiesDriverManager *D3DDriver::D3DGraphicsDriverManager::vf14()
{
    return capabilitiesManager;
}
