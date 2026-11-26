#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DViewport.h" // verified class header (tools/adopt.py)
#include "D3DDriver/D3DStateCache.h" // verified class header (tools/adopt.py)
#include <d3d9.h>
#include <string.h>
#include "D3DDriver/D3DVertexStreamDriver.h" // verified class header (tools/adopt.py)
#include "D3DDriver/D3DBatch.h"
#include "D3DDriver/D3DPixelShader.h" // verified class header (tools/adopt.py)
#include "D3DDriver/D3DRenderFX.h" // verified class header (tools/adopt.py)
#include <windows.h>
#include "D3DDriver/D3DTexture2D.h"
#include <new>
#include "D3DDriver/D3DTextureVolume.h" // verified class header (tools/adopt.py)
#include "D3DDriver/D3DTextureCubeMap.h"
#include "D3DDriver/D3DRenderTarget.h"
#include <dao_x87.h>
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DUmbraRenderer.h"
#include "D3DDriver/D3DSwapChain.h"
#include "D3DDriver/D3DIndexStreamDriver.h" // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
#include "D3DDriver/D3DResetable.h"
#include "D3DDriver/D3DStateCache.h"
#include "Multithreading/Mutex.h" // verified class header (tools/adopt.py)
#include "D3DDriver/D3DGraphicsCapabilitiesDriver.h" // verified class header (tools/adopt.py)
#include "D3DDriver/D3DGraphicsCapabilitiesDriver.h"
#include <math.h>
#include "Stub.h"

// The capabilities header carries a minimal driver view; this file needs the fuller layout below.
#define D3DGraphicsDriver D3DGraphicsDriverCapsView
#undef D3DGraphicsDriver

namespace D3DDriver
{

}

class CClientOptions
{
public:
    int pad0[0x520 / 4];
};

extern CClientOptions* g_ClientOptions;

namespace D3DDriver
{

}

static __forceinline float U2F(unsigned int v)
{
    return (float)v;
}

struct IDirect3DDevice9;

namespace D3DDriver
{
struct D3DVIEWPORTX {
    unsigned X, Y, Width, Height;
    float MinZ, MaxZ;
};
}

static __forceinline unsigned int ToUsage(unsigned int flags)
{
    unsigned int usage = ((flags & 1) << 1 | flags & 4) << 6 | flags & 2;
    usage *= 4;
    usage |= flags >> 3 & 1;
    return usage;
}

namespace D3DDriver
{
class D3DStream
{
public:
    virtual void Destroy(int freeMemory);
    virtual unsigned char GetFlags();
};
}

namespace D3DDriver
{
class D3DPixelShaderObject
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void* GetNativePixelShader();
};
}

namespace D3DDriver
{
class D3DShaderObject
{
public:
    virtual void unk0(int flags);
    virtual int unk4();
};
}

extern const unsigned int DAT_00b2dc30[67];

__forceinline unsigned ConvertUsage(unsigned f)
{
    unsigned a = f & 1;
    a = a << 1;
    a = a | (f & 4);
    a = a << 6;
    a = a | (f & 2);
    a = a << 1;
    a = a << 1;
    return a | ((f >> 3) & 1);
}

extern "C" HRESULT WINAPI D3DXCreateVolumeTextureFromFileInMemoryEx(IDirect3DDevice9* dev, LPCVOID data, UINT dataSize,
    UINT w, UINT h, UINT d, UINT mips, DWORD usage, D3DFORMAT fmt, D3DPOOL pool, DWORD filter, DWORD mipFilter,
    DWORD colorKey, void* srcInfo, PALETTEENTRY* palette, IDirect3DVolumeTexture9** texture);

HRESULT __stdcall D3DXCreateTextureFromFileInMemoryEx(IDirect3DDevice9*, const void*, unsigned, unsigned, unsigned,
    unsigned, unsigned, D3DFORMAT, D3DPOOL, unsigned, unsigned, D3DCOLOR, void*, void*, IDirect3DTexture9**);

namespace D3DDriver
{
struct TextureFlags {
    unsigned dynamic : 1;
    unsigned writeOnly : 1;
    unsigned autoGenMipmap : 1;
    unsigned renderTarget : 1;
};
}

static __forceinline int ConvertUsage(unsigned f, unsigned pool, unsigned& p)
{
    int a = f & 1;
    a = a << 1;
    a = a | (f & 4);
    a = a << 6;
    a = a | (f & 2);
    a = a << 1;
    a = a << 1;
    p = D3DDriver::D3DGraphicsDriver::s_poolToD3D[pool];
    return a | ((f >> 3) & 1);
}

namespace D3DDriver
{
class D3DTexture
{
public:
    virtual void Slot0(int flags);
    virtual int Slot1();
};
}

struct IDirect3DSurface9;

class TextureStandIn
{
public:
    virtual ~TextureStandIn();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3(int stage);
};

namespace D3DDriver
{
class D3DSubTexture
{
public:
    virtual void* GetNative();
};
}

namespace D3DDriver
{
class D3DTextureObject
{
public:
    int pad0[0x2c / 4];
    D3DSubTexture sub;
};
}

extern void* g_graphics;

struct GammaRamp {
    unsigned short red[256];
    unsigned short green[256];
    unsigned short blue[256];
};

void* __cdecl memset(void* dst, int value, unsigned int count);

struct IDirect3DSwapChain9;

namespace D3DDriver
{
struct ResetableDriverLayout {
public:
    int pad0[0x100 / 4];
    IDirect3DDevice9* device;
    int pad1[(0x174 - 0x104) / 4];
    ECBase::ECDynArray<D3DResetable*> resetables; // proxy +0x174, first +0x178
    int pad2[(0x1ac - 0x184) / 4];
    D3DStateCache stateCache;
};
}

namespace D3DDriver
{
class D3DGraphicsDriverManager;
}

// From src/Rendering/0x008681B0_D3DDriver_D3DGraphicsDriver_ClearStateValueTables.cpp

// FUNCTION: 0x008681B0
void D3DDriver::D3DGraphicsDriver::ClearStateValueTables()
{
    for (int i = 0; i < 0x33; ++i)
        renderStateValueTable[i] = 0;
    for (int i = 0; i < 11; ++i)
        samplerStateValueTable[i] = 0;
}

// From src/Rendering/0x00868210_D3DDriver_D3DGraphicsDriver_InitStateValueTables.cpp
// FUNCTION: 0x00868210
void D3DDriver::D3DGraphicsDriver::InitStateValueTables()
{
    int one = 1;
    int two = 2;
    int three = 3;
    int four = 4;
    int five = 5;
    int seven = 7;
    renderStateValueTable[0] = 0;
    renderStateValueTable[1] = one;
    renderStateValueTable[2] = two;
    renderStateValueTable[3] = one;
    renderStateValueTable[4] = two;
    renderStateValueTable[5] = three;
    renderStateValueTable[6] = one;
    renderStateValueTable[7] = two;
    renderStateValueTable[8] = one;
    renderStateValueTable[9] = two;
    renderStateValueTable[10] = three;
    renderStateValueTable[11] = four;
    renderStateValueTable[12] = five;
    renderStateValueTable[13] = 6;
    renderStateValueTable[14] = seven;
    renderStateValueTable[15] = 8;
    renderStateValueTable[16] = 9;
    renderStateValueTable[17] = 10;
    renderStateValueTable[18] = 11;
    renderStateValueTable[21] = 14;
    renderStateValueTable[22] = 15;
    renderStateValueTable[23] = one;
    renderStateValueTable[24] = two;
    renderStateValueTable[25] = three;
    renderStateValueTable[26] = one;
    renderStateValueTable[27] = two;
    renderStateValueTable[28] = three;
    renderStateValueTable[29] = four;
    renderStateValueTable[30] = five;
    renderStateValueTable[31] = 6;
    renderStateValueTable[32] = seven;
    renderStateValueTable[33] = 8;
    renderStateValueTable[34] = 0;
    renderStateValueTable[35] = one;
    renderStateValueTable[36] = two;
    renderStateValueTable[37] = three;
    renderStateValueTable[38] = one;
    renderStateValueTable[39] = two;
    renderStateValueTable[40] = three;
    renderStateValueTable[41] = four;
    renderStateValueTable[42] = five;
    renderStateValueTable[43] = 6;
    renderStateValueTable[44] = seven;
    renderStateValueTable[45] = 8;
    renderStateValueTable[46] = one;
    renderStateValueTable[47] = two;
    renderStateValueTable[48] = three;
    renderStateValueTable[49] = four;
    renderStateValueTable[50] = five;
    samplerStateValueTable[0] = one;
    samplerStateValueTable[1] = two;
    samplerStateValueTable[2] = three;
    samplerStateValueTable[3] = four;
    samplerStateValueTable[4] = five;
    samplerStateValueTable[5] = 0;
    samplerStateValueTable[6] = one;
    samplerStateValueTable[7] = two;
    samplerStateValueTable[8] = three;
    samplerStateValueTable[9] = 6;
    samplerStateValueTable[10] = seven;
}

// From src/Rendering/0x00868400_D3DDriver_D3DGraphicsDriver_Present.cpp
// FUNCTION: 0x00868400
bool D3DDriver::D3DGraphicsDriver::Present()
{
    void* dev = device;
    int hr = ((int(__stdcall*)(void*, int, int, int, int))(*(void***)dev)[0x44 / 4])(dev, 0, 0, 0, 0);
    if (hr == 0x88760868)
        return false;
    return true;
}

// From src/Rendering/0x00868420_D3DDriver_D3DGraphicsDriver_GetDisplaySettings.cpp
// FUNCTION: 0x00868420
DisplaySettings D3DDriver::D3DGraphicsDriver::GetDisplaySettings()
{
    DisplaySettings r;
    if (parameterCopy != 0) {
        r.width = parameterCopy->width;
        r.height = parameterCopy->height;
    } else {
        D3DDISPLAYMODE mode;
        device->GetDisplayMode(0, &mode);
        r.width = mode.Width;
        r.height = mode.Height;
    }
    r.windowed = windowed;
    return r;
}

// From src/Rendering/0x00868490_D3DDriver_D3DGraphicsDriver_SetClearColor.cpp
// FUNCTION: 0x00868490
void D3DDriver::D3DGraphicsDriver::SetClearColor(float r, float g, float b, float a)
{
    unsigned int ur = (unsigned int)(r * 255.0);
    unsigned int ua = (unsigned int)(a * 255.0);
    unsigned int ug = (unsigned int)(g * 255.0);
    unsigned int ub = (unsigned int)(b * 255.0);
    unsigned int v = (ur & 0xff) | ((ua & 0xff) << 8);
    v = (v << 8) | (ug & 0xff);
    v = (v << 8) | (ub & 0xff);
    clearColor = v;
}

// From src/Rendering/0x00868550_D3DDriver_D3DGraphicsDriver_GetClearColor.cpp
// FUNCTION: 0x00868550
void D3DDriver::D3DGraphicsDriver::GetClearColor(float* r, float* g, float* b, float* a)
{
    *r = (float)*((unsigned char*)&clearColor + 2);
    *g = (float)*((unsigned char*)&clearColor + 1);
    *b = (float)*((unsigned char*)&clearColor + 0);
    *a = (float)*((unsigned char*)&clearColor + 3);
}

// From src/Rendering/0x008685B0_D3DDriver_D3DGraphicsDriver_SetClearDepth.cpp
// FUNCTION: 0x008685B0
void D3DDriver::D3DGraphicsDriver::SetClearDepth(float depth)
{
    clearDepth = depth;
}

// From src/Rendering/0x008685C0_D3DDriver_D3DGraphicsDriver_SetClearStencil.cpp
// FUNCTION: 0x008685C0
void D3DDriver::D3DGraphicsDriver::SetClearStencil(unsigned int value)
{
    clearStencil = value;
}

// From src/Rendering/0x008685D0_D3DDriver_D3DGraphicsDriver_SetScissorRect.cpp
// FUNCTION: 0x008685D0
void D3DDriver::D3DGraphicsDriver::SetScissorRect(const tagRECT* rect)
{
    device->SetScissorRect(rect);
}

// From src/Rendering/0x008685F0_D3DDriver_D3DGraphicsDriver_Clear.cpp
// FUNCTION: 0x008685F0
void D3DDriver::D3DGraphicsDriver::Clear(unsigned int flags)
{
    D3DVIEWPORTX vp;
    ((int(__stdcall*)(void*, void*))(*(void***)device)[0xc0 / 4])(device, &vp);
    bool restore = false;
    if (vp.X > 0) {
        D3DVIEWPORTX nvp;
        nvp.X = 0;
        nvp.Y = 0;
        nvp.Width = ((unsigned int*)parameterCopy)[4];
        nvp.Height = ((unsigned int*)parameterCopy)[5];
        nvp.MinZ = vp.MinZ;
        nvp.MaxZ = vp.MaxZ;
        ((int(__stdcall*)(void*, void*))(*(void***)device)[0xbc / 4])(device, &nvp);
        restore = true;
    }
    ((int(__stdcall*)(void*, unsigned, unsigned, unsigned, unsigned, float, unsigned))(*(void***)device)[0xac / 4])(
        device, 0, 0, flags & 7, clearColor, clearDepth, clearStencil);
    if (restore) {
        ((int(__stdcall*)(void*, void*))(*(void***)device)[0xbc / 4])(device, &vp);
    }
}

// From src/Rendering/0x008686C0_D3DDriver_D3DGraphicsDriver_CreateViewport.cpp
// FUNCTION: 0x008686C0
Graphics::IViewport* D3DDriver::D3DGraphicsDriver::CreateViewport()
{
    return new D3DViewport();
}

// From src/Rendering/0x00868730_D3DDriver_D3DGraphicsDriver_BeginScene.cpp
// FUNCTION: 0x00868730
void D3DDriver::D3DGraphicsDriver::BeginScene()
{
    if (!inScene) {
        IDirect3DDevice9* dev = device;
        dev->BeginScene();
        inScene = true;
    }
    stateCache.FUN_0086F420();
}

// From src/Rendering/0x00868760_D3DDriver_D3DGraphicsDriver_EndScene.cpp
// FUNCTION: 0x00868760
void D3DDriver::D3DGraphicsDriver::EndScene()
{
    if (inScene) {
        stateCache.Flush(0);
        IDirect3DDevice9* dev = device;
        dev->EndScene();
        inScene = false;
    }
}

// From src/Rendering/0x008687A0_D3DDriver_D3DGraphicsDriver_IsInScene.cpp
// FUNCTION: 0x008687A0
bool D3DDriver::D3DGraphicsDriver::IsInScene()
{
    return inScene;
}

// From src/Rendering/0x008687B0_D3DDriver_D3DGraphicsDriver_CreateVertexStream.cpp
// FUNCTION: 0x008687B0
Graphics::VertexRenderStream* D3DDriver::D3DGraphicsDriver::CreateVertexStream(
    void* data, unsigned int size, unsigned int flags, int a4, bool a5, bool a6)
{
    unsigned int length = size;
    unsigned int usage = ToUsage(flags);
    IDirect3DVertexBuffer9* buffer;
    device->CreateVertexBuffer(size, usage, 0, D3DPOOL_DEFAULT, &buffer, 0);

    if (data) {
        void* locked = 0;
        buffer->Lock(0, 0, &locked, 0);
        memcpy(locked, data, length);
        buffer->Unlock();
    }
    return new D3DVertexStreamDriver(buffer, length, usage, data, a4, a5, a6, this);
}

// From src/Rendering/0x008688C0_D3DDriver_D3DGraphicsDriver_DestroyStream.cpp
// FUNCTION: 0x008688C0
void D3DDriver::D3DGraphicsDriver::DestroyStream(Graphics::RenderStream* stream_)
{
    D3DStream* stream = (D3DStream*)stream_;
    if (stream->GetFlags() & 2)
        stream->Destroy(1);
    else
        stream->Destroy(1);
}

// From src/Rendering/0x008688E0_D3DDriver_D3DGraphicsDriver_DrawBatch.cpp
// FUNCTION: 0x008688E0
void D3DDriver::D3DGraphicsDriver::DrawBatch(Graphics::Batch* batch_, int p2, int p3, int p4, int p5)
{
    D3DBatch* batch = (D3DBatch*)batch_;
    if (batch->vf04() & 0x10) {
        if (batch->indexed) {
            DrawBatchIndexedRange((int)batch, batch->GetParam(), batch->GetResourceContext(), batch->GetVertexCount(),
                batch->vf1C(), batch->vf0C(), p2, p3, p4, p5);
            return;
        }
        DrawBatchRange(batch, batch->GetParam(), batch->vf0C(), p2, p3, p4, p5);
        return;
    }
    batch->Draw(&stateCache, p2, p3, p4, p5);
}

// From src/Rendering/0x008689A0_D3DDriver_D3DGraphicsDriver_DrawBatchRange.cpp
// FUNCTION: 0x008689A0
void D3DDriver::D3DGraphicsDriver::DrawBatchRange(
    Graphics::Batch* batch, int p2, int p3, int p4, int p5, int p6, int p7)
{
    ((D3DBatch*)batch)->DrawRange(&stateCache, p2, p3, p4, p5, p6, p7);
}

// From src/Rendering/0x00868A20_D3DDriver_D3DGraphicsDriver_CreatePixelShaderFromBytecode.cpp
// FUNCTION: 0x00868A20
Graphics::PixelShader* D3DDriver::D3DGraphicsDriver::CreatePixelShaderFromBytecode(void* bytecode)
{
    if (device != 0) {
        return new D3DPixelShader(bytecode, device, this);
    }
    return 0;
}

// From src/Rendering/0x00868B40_D3DDriver_D3DGraphicsDriver_CreateEffectFromMemory.cpp
// FUNCTION: 0x00868B40
Graphics::RenderFX* D3DDriver::D3DGraphicsDriver::CreateEffectFromMemory(const void* data, unsigned int size)
{
    if (device != 0) {
        return new D3DRenderFX(data, device, size);
    }
    return 0;
}

// From src/Rendering/0x00868CF0_D3DDriver_D3DGraphicsDriver_SetPixelShader.cpp
// FUNCTION: 0x00868CF0
void D3DDriver::D3DGraphicsDriver::SetPixelShader(void* obj_)
{
    D3DPixelShaderObject* obj = (D3DPixelShaderObject*)obj_;
    void* pixelShader = obj->GetNativePixelShader();
    stateCache.SetPixelShader(pixelShader, false);
}

// From src/Rendering/0x00868D10_D3DDriver_D3DGraphicsDriver_SetVertexShader.cpp
// FUNCTION: 0x00868D10
void D3DDriver::D3DGraphicsDriver::SetVertexShader(void* obj)
{
    stateCache.SetVertexShader(*(void**)((char*)obj + 0x18), false);
}

// From src/Rendering/0x00868D30_D3DDriver_D3DGraphicsDriver_DestroyShader.cpp
// FUNCTION: 0x00868D30
void D3DDriver::D3DGraphicsDriver::DestroyShader(void* shader_)
{
    D3DShaderObject* shader = (D3DShaderObject*)shader_;
    int r = shader->unk4();
    if (r == 1)
        shader->unk0(1);
    else
        shader->unk0(1);
}

// From src/Rendering/0x00868D50_D3DDriver_D3DGraphicsDriver_SetVertexShaderConstantsFloat.cpp
// FUNCTION: 0x00868D50
void D3DDriver::D3DGraphicsDriver::SetVertexShaderConstantsFloat(int startRegister, void* data, int count)
{
    device->SetVertexShaderConstantF(startRegister, (const float*)data, count);
}

// From src/Rendering/0x00868D80_D3DDriver_D3DGraphicsDriver_SetVertexShaderConstantsInt.cpp
// FUNCTION: 0x00868D80
void D3DDriver::D3DGraphicsDriver::SetVertexShaderConstantsInt(int startRegister, void* data_, int count)
{
    const int* data = (const int*)data_;
    device->SetVertexShaderConstantI(startRegister, data, count);
}

// From src/Rendering/0x00868DB0_D3DDriver_D3DGraphicsDriver_SetPixelShaderConstantsFloat.cpp
// FUNCTION: 0x00868DB0
void D3DDriver::D3DGraphicsDriver::SetPixelShaderConstantsFloat(int startRegister, void* data, int count)
{
    device->SetPixelShaderConstantF(startRegister, (const float*)data, count);
}

// From src/Rendering/0x00868DE0_D3DDriver_D3DGraphicsDriver_SetPixelShaderConstantsInt.cpp
// FUNCTION: 0x00868DE0
void D3DDriver::D3DGraphicsDriver::SetPixelShaderConstantsInt(int startRegister, void* data, int count)
{
    device->SetPixelShaderConstantI(startRegister, (const int*)data, count);
}

// From src/Rendering/0x00868E10_D3DDriver_D3DGraphicsDriver_SetShaderConstants.cpp
// FUNCTION: 0x00868E10
void D3DDriver::D3DGraphicsDriver::SetShaderConstants(
    int startRegister, void* data, int count, bool vertex, bool isFloat)
{
    if (vertex) {
        if (isFloat) {
            device->SetVertexShaderConstantF(startRegister, (const float*)data, count);
            return;
        }
        device->SetVertexShaderConstantI(startRegister, (const int*)data, count);
        return;
    }
    if (isFloat) {
        device->SetPixelShaderConstantF(startRegister, (const float*)data, count);
        return;
    }
    device->SetPixelShaderConstantI(startRegister, (const int*)data, count);
}

// From src/Rendering/0x00868E90_D3DDriver_D3DGraphicsDriver_SetRenderState.cpp
// FUNCTION: 0x00868E90
void D3DDriver::D3DGraphicsDriver::SetRenderState(unsigned int state, unsigned int value)
{
    int v;
    switch (state) {
    case 9:
    case 0x18:
    case 0x19:
    case 0x1a:
    case 0x20:
    case 0x23:
    case 0x2e:
        v = value;
        break;
    default:
        v = renderStateValueTable[value];
    }
    stateCache.SetRenderState(DAT_00b2dc30[state], v, false);
}

// From src/Rendering/0x00868F10_D3DDriver_D3DGraphicsDriver_SetSamplerState.cpp
// FUNCTION: 0x00868F10
void D3DDriver::D3DGraphicsDriver::SetSamplerState(int sampler, int state, int value)
{
    if (sampler != -1) {
        int v;
        switch (state) {
        case 6:
        case 8:
        case 11:
            v = value;
            break;
        default:
            v = samplerStateValueTable[value];
            break;
        }
        stateCache.SetSamplerState(sampler, s_samplerStateToD3D[state], v, false);
    }
}

// From src/Rendering/0x00868F60_D3DDriver_D3DGraphicsDriver_SetSamplerStateUnchecked.cpp
// FUNCTION: 0x00868F60
void D3DDriver::D3DGraphicsDriver::SetSamplerStateUnchecked(int sampler, int state, int value)
{
    switch (state) {
    case 6:
    case 8:
    case 11:
        break;
    default:
        value = samplerStateValueTable[value];
        break;
    }
    stateCache.SetSamplerState(sampler, s_samplerStateToD3D[state], value, false);
}

// From src/Rendering/0x00868FB0_D3DDriver_D3DGraphicsDriver_CreateTexture2D.cpp
// FUNCTION: 0x00868FB0
Graphics::Texture2D* D3DDriver::D3DGraphicsDriver::CreateTexture2D(
    int width, int height, int levels, unsigned int usage, int formatIndex, int pool)
{
    unsigned inputUsage = usage;
    unsigned flags = ConvertUsage(inputUsage);
    flags &= 0xfffffdff;
    int d3dPool = s_poolToD3D[pool];
    inputUsage &= 8;
    if (inputUsage) {
        d3dPool = 0;
        pool = 0;
    }
    if (d3dPool == 0 && inputUsage == 0)
        flags |= 0x200;
    int d3dFormat = s_formatToD3D[formatIndex];
    device->CreateTexture(
        width, height, levels, flags, (D3DFORMAT)d3dFormat, (D3DPOOL)d3dPool, (IDirect3DTexture9**)&usage, 0);
    if (usage == 0) {
        return 0;
    }
    unsigned elementSize = s_formatElementSize[formatIndex];
    D3DTexture2D* result
        = new D3DTexture2D((IDirect3DTexture9*)usage, width, height, levels, flags, d3dFormat, elementSize, pool, this);
    result->SetFormat(formatIndex);
    return result;
}

// From src/Rendering/0x008690F0_D3DDriver_D3DGraphicsDriver_CreateVolumeTextureFromMemory.cpp
// FUNCTION: 0x008690F0
Graphics::TextureVolume* D3DDriver::D3DGraphicsDriver::CreateVolumeTextureFromMemory(unsigned int width,
    unsigned int height, unsigned int depth, unsigned int mips, unsigned int flags, int formatIndex, const void* data,
    unsigned int dataSize)
{
    IDirect3DVolumeTexture9* tex;
    unsigned upper = ((flags & 1) ? D3DUSAGE_DYNAMIC : 0) | ((flags & 4) ? D3DUSAGE_AUTOGENMIPMAP : 0);
    upper |= ((flags & 2) ? D3DUSAGE_WRITEONLY : 0);
    D3DFORMAT d3dFmt = s_formatToD3D[formatIndex];
    unsigned target = ((flags & 8) ? D3DUSAGE_RENDERTARGET : 0);
    unsigned usage = target | upper;
    D3DXCreateVolumeTextureFromFileInMemoryEx(device, data, dataSize, width, height, depth, mips, flags, d3dFmt,
        D3DPOOL_MANAGED, 0xffffffff, 0xffffffff, usage, 0, 0, &tex);
    unsigned elemSize = s_formatElementSize[formatIndex];
    int fmt = formatIndex;
    D3DTextureVolume* obj = new D3DTextureVolume(
        tex, width, height, depth, mips, d3dFmt, elemSize, reinterpret_cast<D3DDriver::D3DGraphicsDriver*>(this));
    obj->SetFormat(fmt);
    return obj;
}

// From src/Rendering/0x00869200_D3DDriver_D3DGraphicsDriver_CreateTextureFromMemory.cpp
// FUNCTION: 0x00869200
Graphics::Texture2D* D3DDriver::D3DGraphicsDriver::CreateTextureFromMemory(const void* data, unsigned int size)
{
    int w = textureLoadWidth < 0 ? -2 : textureLoadWidth;
    int h = textureLoadHeight < 0 ? -2 : textureLoadHeight;

    textureLoadWidth = -1;
    textureLoadHeight = -1;
    IDirect3DTexture9* tex = 0;
    if (D3DXCreateTextureFromFileInMemoryEx(
            device, data, size, w, h, 1, 0, D3DFMT_UNKNOWN, D3DPOOL_MANAGED, -1, -1, 0, 0, 0, &tex)
        < 0)
        return 0;
    IDirect3DSurface9* surf;
    tex->GetSurfaceLevel(0, &surf);
    D3DSURFACE_DESC desc;
    surf->GetDesc(&desc);
    int value;
    switch (desc.Format) {
    case 32:
        value = 7;
        break;
    case 33:
        value = 8;
        break;
    case 21:
        value = 3;
        break;
    case 22:
        value = 4;
        break;
    case 20:
        value = 2;
        break;
    default:
        surf->Release();
        tex->Release();
        return 0;
    }
    D3DTexture2D* obj = new D3DTexture2D(tex, desc.Width, desc.Height, 0, 0, desc.Format, 4, 1, this);
    obj->SetFormat(value);
    return obj;
}

// From src/Rendering/0x008693C0_D3DDriver_D3DGraphicsDriver_CreateTextureCubeMap.cpp
// FUNCTION: 0x008693C0
Graphics::TextureCubeMap* D3DDriver::D3DGraphicsDriver::CreateTextureCubeMap(
    unsigned int edge, unsigned int levels, unsigned int flags, unsigned int fmt, unsigned int pool)
{
    unsigned f = flags;
    unsigned p;
    unsigned usage = ConvertUsage(f, pool, p);
    unsigned format = s_formatToD3D[fmt];
    if (f & 8)
        p = 0;
    IDirect3DCubeTexture9* tex;
    device->CreateCubeTexture(
        edge, levels, usage, (D3DFORMAT)format, (D3DPOOL)p, reinterpret_cast<IDirect3DCubeTexture9**>(&tex), 0);
    unsigned bpp = s_formatElementSize[fmt];
    D3DTextureCubeMap* result = new D3DTextureCubeMap(tex, edge, levels, usage, format, bpp, pool, this);
    result->SetFormat(fmt);
    return result;
}

// From src/Rendering/0x008694D0_D3DDriver_D3DGraphicsDriver_CreateVolumeTexture.cpp
// FUNCTION: 0x008694D0
Graphics::TextureVolume* D3DDriver::D3DGraphicsDriver::CreateVolumeTexture(
    unsigned int width, unsigned int height, unsigned int depth, unsigned int levels, unsigned int usage, int format)
{
    IDirect3DVolumeTexture9* d3dTex;
    D3DFORMAT d3dFmt = s_formatToD3D[format];
    unsigned int a = ((usage & 1) ? D3DUSAGE_DYNAMIC : 0) | ((usage & 4) ? D3DUSAGE_AUTOGENMIPMAP : 0);
    a |= (usage & 2) ? D3DUSAGE_WRITEONLY : 0;
    unsigned int b = (usage & 8) ? D3DUSAGE_RENDERTARGET : 0;
    unsigned int bits = b | a;
    device->CreateVolumeTexture(width, height, depth, levels, bits, d3dFmt, D3DPOOL_MANAGED, &d3dTex, 0);
    usage = s_formatElementSize[format];
    D3DTextureVolume* obj = new D3DTextureVolume(d3dTex, width, height, depth, levels, d3dFmt, usage, this);
    obj->SetFormat(format);
    return obj;
}

// From src/Rendering/0x008695D0_D3DDriver_D3DGraphicsDriver_DestroyTexture.cpp
// FUNCTION: 0x008695D0
void D3DDriver::D3DGraphicsDriver::DestroyTexture(void* texture_)
{
    D3DTexture* texture = (D3DTexture*)texture_;
    if (texture) {
        if (texture->Slot1() == 1) {
            texture->Slot0(1);
        } else if (texture->Slot1() == 2) {
            texture->Slot0(1);
        } else {
            texture->Slot0(1);
        }
    }
}

// From src/Rendering/0x00869610_D3DDriver_D3DGraphicsDriver_CreateBackBufferRenderTarget.cpp
// FUNCTION: 0x00869610
Graphics::RenderTarget* D3DDriver::D3DGraphicsDriver::CreateBackBufferRenderTarget(int index, int a2)
{
    IDirect3DSurface9* backBuffer;
    IDirect3DSurface9* depth;
    ((int(__stdcall*)(void*, unsigned int, int, int, IDirect3DSurface9**))(*(void***)device)[0x48 / 4])(
        device, 0, index, 0, &backBuffer);
    int hr = ((int(__stdcall*)(void*, IDirect3DSurface9**))(*(void***)device)[0xa0 / 4])(device, &depth);
    if (hr == (int)0x88760866)
        depth = 0;
    return (Graphics::RenderTarget*)new D3DRenderTarget(backBuffer, depth, 1, this, 1, index);
}

// From src/Rendering/0x00869840_D3DDriver_D3DGraphicsDriver_StretchRect.cpp
// FUNCTION: 0x00869840
void D3DDriver::D3DGraphicsDriver::StretchRect(
    void* src, void* dst, const tagRECT* srcRect, const tagRECT* dstRect, int filter)
{
    device->StretchRect(((D3DRenderTarget*)src)->vf1C(), srcRect, ((D3DRenderTarget*)dst)->vf1C(), dstRect,
        (D3DTEXTUREFILTERTYPE)samplerStateValueTable[filter]);
}

// From src/Rendering/0x00869890_D3DDriver_D3DGraphicsDriver_SetTexture.cpp
// FUNCTION: 0x00869890
void D3DDriver::D3DGraphicsDriver::SetTexture(void* texture, int stage)
{
    if (texture != 0) {
        ((TextureStandIn*)texture)->slot3(stage);
        return;
    }
    stateCache.SetTexture(stage, 0, false);
}

// From src/Rendering/0x008698C0_D3DDriver_D3DGraphicsDriver_UpdateTexture.cpp
// FUNCTION: 0x008698C0
void D3DDriver::D3DGraphicsDriver::UpdateTexture(void* src_, void* dst_)
{
    D3DTextureObject* src = (D3DTextureObject*)src_;
    D3DTextureObject* dst = (D3DTextureObject*)dst_;
    void** vt = *(void***)device;
    ((void(__stdcall*)(void*, void*, void*))vt[0x7c / 4])(device, src->sub.GetNative(), dst->sub.GetNative());
}

// From src/Rendering/0x00869900_D3DDriver_D3DGraphicsDriver_CopyBackBufferToSurface.cpp
// FUNCTION: 0x00869900
void D3DDriver::D3DGraphicsDriver::CopyBackBufferToSurface(void* target, int index)
{
    void* surface = target;
    if (surface) {
        ((int(__stdcall*)(void*, unsigned int, int, unsigned int, void**))(*(void***)device)[0x48 / 4])(
            device, 0, index, 0, &target);
        void* dst = ((void*(__thiscall*)(void*))(*(void***)surface)[0x1c / 4])(surface);
        ((int(__stdcall*)(void*, void*, void*, void*, void*, unsigned int))(*(void***)device)[0x88 / 4])(
            device, target, 0, dst, 0, 0);
        ((int(__stdcall*)(void*))(*(void***)target)[8 / 4])(target);
    }
}

// From src/Rendering/0x00869980_D3DDriver_D3DGraphicsDriver_UnbindRenderTarget.cpp
// FUNCTION: 0x00869980
void D3DDriver::D3DGraphicsDriver::UnbindRenderTarget(unsigned int index)
{
    device->SetRenderTarget(index, 0);
}

// From src/Rendering/0x008699F0_D3DDriver_D3DGraphicsDriver_PackColor.cpp
// FUNCTION: 0x008699F0
unsigned int D3DDriver::D3DGraphicsDriver::PackColor(const float* color)
{
    int a = DAO_FloatToInt(color[3]);
    int r = DAO_FloatToInt(color[0]);
    int g = DAO_FloatToInt(color[1]);
    int b = DAO_FloatToInt(color[2]);
    return ((((r & 0xff) | (a << 8)) << 8 | (g & 0xff)) << 8) | (b & 0xff);
}

// From src/Rendering/0x00869A60_D3DDriver_D3DGraphicsDriver_HasDisplaySettingsChanged.cpp
// FUNCTION: 0x00869A60
bool D3DDriver::D3DGraphicsDriver::HasDisplaySettingsChanged(const D3DDisplaySettings* settings)
{
    const D3DDisplaySettings* p = parameterCopy;
    if (settings->unk0 == p->unk0 && settings->unk4 == p->unk4 && settings->unkC == p->unkC)
        return false;
    return true;
}

// From src/Rendering/0x00869A90_D3DDriver_D3DGraphicsDriver_ToggleFullscreen.cpp
// FUNCTION: 0x00869A90
bool D3DDriver::D3DGraphicsDriver::ToggleFullscreen()
{
    windowed = (windowed == false);
    CreationParameters settings = *(CreationParameters*)parameterCopy;
    int nowWindowed = (settings.pp.Windowed == 0);
    int mode[15];
    mode[0] = 1;
    mode[1] = 2;
    mode[2] = 1;
    mode[3] = 0;
    mode[4] = 2;
    settings.pp.Windowed = nowWindowed;
    mode[6] = 0;
    mode[7] = 2;
    mode[8] = 2;
    mode[9] = 2;
    mode[10] = 2;
    mode[11] = 2;
    mode[12] = 2;
    mode[13] = 0;
    mode[14] = 0;
    int left, top, right, bottom;
    if (nowWindowed != 0) {
        left = windowedRect.left;
        top = windowedRect.top;
        right = windowedRect.right;
        bottom = windowedRect.bottom;
    } else {
        left = fullscreenRect.left;
        top = fullscreenRect.top;
        right = fullscreenRect.right;
        bottom = fullscreenRect.bottom;
    }
    int w = right - left;
    int h = bottom - top;
    if (w > 0 && h > 0) {
        mode[5] = 2;
        settings.pp.BackBufferWidth = w;
        settings.pp.BackBufferHeight = h;
    } else {
        mode[5] = 0;
    }
    return manager->FindBestCreationParameters(&settings, (int*)&settings, mode, hwnd, this, true);
}

// From src/Rendering/0x00869B90_D3DDriver_D3DGraphicsDriver_SetDisplaySettings.cpp
// FUNCTION: 0x00869B90
bool D3DDriver::D3DGraphicsDriver::SetDisplaySettings(const D3DDisplaySettings* settings)
{
    ::operator delete(parameterCopy);
    D3DDisplaySettings* p = (D3DDisplaySettings*)::operator new(0x48);
    parameterCopy = p;
    *p = *settings;
    return true;
}

// From src/Rendering/0x00869BD0_D3DDriver_D3DGraphicsDriver_ApplyWindowStyle.cpp
// FUNCTION: 0x00869BD0
void D3DDriver::D3DGraphicsDriver::ApplyWindowStyle()
{
    if (windowed) {
        SetWindowLongW(hwnd, -0x10, windowStyle);
    } else {
        SetWindowLongW(hwnd, -0x10, 0x90080000);
    }
    bool ok = ((bool(__thiscall*)(void*))((*(void***)g_graphics)[0xf8 / 4]))(g_graphics);
    if (ok) {
        ShowWindow(hwnd, 5);
    }
}

// From src/Rendering/0x00869C30_D3DDriver_D3DGraphicsDriver_SetGammaRamp.cpp
// FUNCTION: 0x00869C30
void D3DDriver::D3DGraphicsDriver::SetGammaRamp(const int* red, const int* green, const int* blue)
{
    if (device != 0) {
        GammaRamp ramp;
        memcpy(ramp.red, red, 512);
        memcpy(ramp.green, green, 512);
        memcpy(ramp.blue, blue, 512);
        ((int(__stdcall*)(void*, unsigned int, unsigned int, void*))(*(void***)device)[0x54 / 4])(device, 0, 0, &ramp);
    }
}

// From src/Rendering/0x00869CC0_D3DDriver_D3DGraphicsDriver_GetUmbraRenderer.cpp
// FUNCTION: 0x00869CC0
void* D3DDriver::D3DGraphicsDriver::GetUmbraRenderer()
{
    if (umbraRenderer == 0) {
        umbraRenderer = new D3DUmbraRenderer(device, this);
    }
    return umbraRenderer;
}

// From src/Rendering/0x00869D40_D3DDriver_D3DGraphicsDriver_DestroyUmbraRenderer.cpp
// FUNCTION: 0x00869D40
void D3DDriver::D3DGraphicsDriver::DestroyUmbraRenderer(void* renderer)
{
    delete umbraRenderer;
    umbraRenderer = 0;
}

// From src/Rendering/0x00869D70_D3DDriver_D3DGraphicsDriver_FlushUmbraLines.cpp
// FUNCTION: 0x00869D70
void D3DDriver::D3DGraphicsDriver::FlushUmbraLines()
{
    if (umbraRenderer != 0)
        umbraRenderer->FlushLines();
}

// From src/Rendering/0x00869F30_D3DDriver_D3DGraphicsDriver_CreateSwapChain.cpp
// FUNCTION: 0x00869F30
Graphics::SwapChain* D3DDriver::D3DGraphicsDriver::CreateSwapChain(
    HWND__* hwnd, int p2, int p3, bool p4, int p5, bool p6)
{
    D3DSURFACE_DESC desc;
    D3DPRESENT_PARAMETERS pp;
    IDirect3DSwapChain9* swap;
    memset(&pp, 0, 0x38);
    IDirect3DDevice9* dev = device;
    int width = p2;
    int height = p3;
    IDirect3DSurface9* backBuffer;
    IDirect3DSurface9* depth;
    pp.BackBufferWidth = width;
    pp.BackBufferHeight = height;
    dev->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &backBuffer);
    backBuffer->GetDesc((D3DSURFACE_DESC*)&desc);
    backBuffer->Release();
    pp.BackBufferFormat = desc.Format;
    pp.BackBufferCount = 0;
    pp.MultiSampleType = desc.MultiSampleType;
    pp.MultiSampleQuality = desc.MultiSampleQuality;
    int effect = (p6 == 1) * 2 + 1;
    pp.hDeviceWindow = hwnd;
    pp.PresentationInterval = 0;
    depth = 0;
    pp.SwapEffect = (D3DSWAPEFFECT)effect;
    pp.Windowed = 1;
    if ((char)(int)p4 != 0) {
        pp.EnableAutoDepthStencil = 1;
        pp.AutoDepthStencilFormat = D3DFMT_D24S8;
        device->CreateDepthStencilSurface(width, height, D3DFMT_D24S8, (D3DMULTISAMPLE_TYPE)desc.MultiSampleType,
            desc.MultiSampleQuality, TRUE, &depth, 0);
    }
    device->CreateAdditionalSwapChain((D3DPRESENT_PARAMETERS*)&pp, &swap);
    return (Graphics::SwapChain*)new D3DDriver::D3DSwapChain(swap, this, hwnd, depth, p6);
}

// From src/Rendering/0x0086A0C0_D3DDriver_D3DGraphicsDriver_CreateDefaultSwapChain.cpp
// FUNCTION: 0x0086A0C0
Graphics::SwapChain* D3DDriver::D3DGraphicsDriver::CreateDefaultSwapChain(bool p)
{
    if (device != 0) {
        IDirect3DSwapChain9* sc = 0;
        IDirect3DSurface9* ds;
        ((int(__stdcall*)(void*, unsigned int, IDirect3DSwapChain9**))(*(void***)device)[0x38 / 4])(device, 0, &sc);
        ((int(__stdcall*)(void*, IDirect3DSurface9**))(*(void***)device)[0xa0 / 4])(device, &ds);
        return (Graphics::SwapChain*)new D3DSwapChain(sc, this, 0, ds, p);
    }
    return 0;
}

// From src/Rendering/0x0086A3F0_D3DDriver_D3DGraphicsDriver_CreateIndexStream.cpp
// FUNCTION: 0x0086A3F0
Graphics::IndexRenderStream* D3DDriver::D3DGraphicsDriver::CreateIndexStream(
    const void* initial, unsigned int size, unsigned int flags, unsigned int fmtIndex)
{
    static const unsigned int s_indexFormatToD3D[2] = { 0x65, 0x66 };
    D3DFORMAT fmt = (D3DFORMAT)s_indexFormatToD3D[fmtIndex];
    unsigned int usage = ToUsage(flags);
    IDirect3DIndexBuffer9* ib;
    device->CreateIndexBuffer(size, usage, fmt, D3DPOOL_DEFAULT, &ib, 0);
    if (initial != 0) {
        void* locked = 0;
        ib->Lock(0, 0, &locked, 0);
        memcpy(locked, initial, size);
        ib->Unlock();
    }
    return new D3DIndexStreamDriver(ib, size, usage, fmt, initial, this);
}

// From src/Rendering/0x0086AF30_D3DDriver_D3DGraphicsDriver_ReleaseResetables.cpp
// FUNCTION: 0x0086AF30
void D3DDriver::D3DGraphicsDriver::ReleaseResetables(bool unused)
{
    unsigned int count = resetables.size();
    for (unsigned int i = 0; i < count; ++i) {
        ((D3DResetable*)*resetables.GetOrDefault(i))->OnDeviceLost(reinterpret_cast<int>(device));
    }
    ApplyWindowStyle();
}

// From src/Rendering/0x0086AFB0_D3DDriver_D3DGraphicsDriver_RestoreResetables.cpp
// FUNCTION: 0x0086AFB0
void D3DDriver::D3DGraphicsDriver::RestoreResetables()
{
    ResetableDriverLayout& layout = *reinterpret_cast<ResetableDriverLayout*>(this);
    if (layout.device != 0) {
        unsigned int count = layout.resetables.size();
        for (unsigned int i = 0; i < count; ++i) {
            typedef void(__thiscall * ResetWithDevice)(D3DResetable*, IDirect3DDevice9*);
            D3DResetable* resource = layout.resetables[i];
            (*reinterpret_cast<ResetWithDevice**>(resource))[2](resource, layout.device);
        }
        layout.stateCache.Reset(this);
    }
}

// From src/Rendering/0x0086B4B0_D3DDriver_D3DGraphicsDriver_SetResetFailed.cpp
// FUNCTION: 0x0086B4B0
void D3DDriver::D3DGraphicsDriver::SetResetFailed(bool param_1)
{
    resetFailed = param_1;
}

// From src/Rendering/0x0086B4E0_D3DDriver_D3DGraphicsDriver_SetTextureLoadSize.cpp
// FUNCTION: 0x0086B4E0
void D3DDriver::D3DGraphicsDriver::SetTextureLoadSize(int width, int height)
{
    textureLoadWidth = width;
    textureLoadHeight = height;
}

// From src/Rendering/0x0086B500_D3DDriver_D3DGraphicsDriver_GetDevice.cpp
// FUNCTION: 0x0086B500
void* D3DDriver::D3DGraphicsDriver::GetDevice()
{
    return device;
}

// From src/Rendering/0x0086B510_D3DDriver_D3DGraphicsDriver_SetMaxAnisotropy.cpp
// FUNCTION: 0x0086B510
void D3DDriver::D3DGraphicsDriver::SetMaxAnisotropy(int value)
{
    maxAnisotropy = value;
}

// From src/Rendering/0x0086B520_D3DDriver_D3DGraphicsDriver_GetMaxAnisotropy.cpp
// FUNCTION: 0x0086B520
int D3DDriver::D3DGraphicsDriver::GetMaxAnisotropy()
{
    return maxAnisotropy;
}

// From src/Rendering/0x0086B530_D3DDriver_D3DGraphicsDriver_GetAspectCorrection.cpp
// FUNCTION: 0x0086B530
float D3DDriver::D3DGraphicsDriver::GetAspectCorrection()
{
    return aspectCorrection;
}

// From src/Rendering/0x0086B560_D3DDriver_D3DGraphicsDriver_QueryTextureFilterSupport.cpp
// FUNCTION: 0x0086B560
void D3DDriver::D3DGraphicsDriver::QueryTextureFilterSupport()
{
    if (device) {
        D3DCAPS9 caps;
        (*(IDirect3DDevice9* volatile*)&device)->GetDeviceCaps(&caps);
        unsigned int f = caps.TextureFilterCaps;
        if (!(f & 0x2000000))
            unsupportedFilterFlags |= 2;
        if (!(f & 0x4000000))
            unsupportedFilterFlags |= 4;
        unsigned int b10 = 0x10, b20 = 0x20;
        if (!(f & 0x200))
            unsupportedFilterFlags |= b10;
        if (!(f & 0x400))
            unsupportedFilterFlags |= b20;
        if (!(f & 0x20000))
            unsupportedFilterFlags |= 0x80;
        unsupportedFilterFlags |= 0x100;
        unsupportedFilterFlags2 |= 8;
        unsupportedFilterFlags2 |= b10;
        unsupportedFilterFlags2 |= b20;
    }
}

// From src/Rendering/0x0086BA80_D3DDriver_D3DGraphicsDriver_D3DGraphicsDriver.cpp
// FUNCTION: 0x0086BA80
D3DDriver::D3DGraphicsDriver::D3DGraphicsDriver(
    unsigned int* params, bool windowed, D3DDriver::D3DGraphicsDriverManager* mgr, HWND hwnd)
    : maxAnisotropy(1)
    , windowed(windowed)
    , manager(mgr)
    , hwnd(hwnd)
    , resetFailed(false)
    , windowStyle(0)
    , resetables()
    , resetablesMutex(true, 0)
    , unsupportedFilterFlags(0)
    , unsupportedFilterFlags2(0)
    , stateCache()
{
    aspectCorrection = 1.0f;
    inScene = false;
    textureLoadWidth = -1;
    textureLoadHeight = -1;
    umbraRenderer = 0;
    resetables.Clear(false);
    parameterCopy = (D3DDisplaySettings*)::operator new(0x48);
    memcpy(parameterCopy, params, 0x48);
    device = 0;
    RECT rc;
    GetClientRect(hwnd, &rc);
    windowedRect = rc;
    RECT rc2;
    GetWindowRect(hwnd, &rc2);
    unk154 = rc2;
    memset(&fullscreenRect, 0, sizeof(fullscreenRect));
    windowStyle = GetWindowLongW(hwnd, -16);
    RECT bounds;
    bounds.left = 0;
    bounds.top = 0;
    bounds.bottom = params[5];
    bounds.right = params[4];
    fullscreenRect = bounds;
    capsDriver = new D3DGraphicsCapabilitiesDriver(this);
    ClearStateValueTables();
    InitStateValueTables();
}

// From src/Rendering/0x00868390_D3DDriver_D3DGraphicsDriver_SetDevice.cpp
// FUNCTION: 0x00868390
void D3DDriver::D3DGraphicsDriver::SetDevice(IDirect3DDevice9* dev)
{
    if (device != 0) {
        device->Release();
    }
    device = dev;
    int caps[0x4c];
    dev->GetDeviceCaps((D3DCAPS9*)caps);
    capsDriver->Initialize((const D3DCAPS9*)caps);
    stateCache.SetDevice(device, (const D3DCAPS9*)caps);
}

// From src/Rendering/0x0086A500_D3DDriver_D3DGraphicsDriver_UpdateAspectCorrection.cpp
// FUNCTION: 0x0086A500
void D3DDriver::D3DGraphicsDriver::UpdateAspectCorrection()
{
    float local_e4 = 1.0f;
    bool bVar6;
    if (g_ClientOptions == 0 || ((Stub*)&g_ClientOptions->pad0[0x520 / 4])->GetByte_0xC() == 0) {
        bVar6 = false;
    } else {
        bVar6 = true;
    }
    void* pvVar1 = parameterCopy;
    if (pvVar1 != 0 && *(int*)((char*)pvVar1 + 0x30) == 0 && !bVar6) {
        DEVMODEW local_e0;
        local_e0.dmSize = 0xdc;
        local_e0.dmDriverExtra = 0;
        BOOL BVar8 = EnumDisplaySettingsW(NULL, (DWORD)-2, &local_e0);
        if (BVar8 != 0 && (local_e0.dmFields & 0x80000) != 0 && (local_e0.dmFields & 0x100000) != 0) {
            unsigned w = *(unsigned*)((char*)parameterCopy + 0x10);
            unsigned h = *(unsigned*)((char*)parameterCopy + 0x14);
            if ((local_e0.dmFields & 0x80) != 0) {
                if (local_e0.dmOrientation == 0 || local_e0.dmOrientation == 2)
                    local_e4 = ((float)local_e0.dmPelsWidth / (float)w) / ((float)local_e0.dmPelsHeight / (float)h);
                else
                    local_e4 = ((float)local_e0.dmPelsHeight / (float)h) / ((float)local_e0.dmPelsWidth / (float)w);
            } else {
                local_e4 = ((float)local_e0.dmPelsWidth / (float)w) / ((float)local_e0.dmPelsHeight / (float)h);
            }
        }
    }
    float d = 1.0f - local_e4;
    d = (float)fabs(d);
    if (d > 0.05f)
        aspectCorrection = local_e4;
    else
        aspectCorrection = 1.0f;
}
