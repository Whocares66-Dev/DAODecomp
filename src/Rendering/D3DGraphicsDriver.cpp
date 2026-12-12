// The original translation unit of the object 0x00867F80..0x0086CCA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /IC:/toolchains/dxsdk-nov2007/x/Include
#include "PCH/GraphicsPCH.h"
#include <d3dx9.h>

#include "CClientOptions.h"
#include "CD3DEnumeration.h"
#include "D3DDriver/CreationParameters.h"
#include "D3DDriver/D3DBatch.h"
#include "D3DDriver/D3DBatchIndex.h"
#include "D3DDriver/D3DGraphicsCapabilitiesDriver.h"
#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "D3DDriver/D3DPixelShader.h"
#include "D3DDriver/D3DRenderFX.h"
#include "D3DDriver/D3DRenderTarget.h"
#include "D3DDriver/D3DResetable.h"
#include "D3DDriver/D3DStateCache.h"
#include "D3DDriver/D3DSwapChain.h"
#include "D3DDriver/D3DTexture2D.h"
#include "D3DDriver/D3DTextureCubeMap.h"
#include "D3DDriver/D3DTextureVolume.h"
#include "D3DDriver/D3DUmbraRenderer.h"
#include "D3DDriver/D3DVertexDeclaration.h"
#include "D3DDriver/D3DVertexShader.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DViewport.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/SwapChain.h"
#include "Graphics/VertexStreamMask.h"
#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ObjectNodeLight.h"
#include "GraphicsStructures/VertexElementMasks.h"
#include "Math/Point4f.h"
#include "Multithreading/Mutex.h"
#include "Multithreading/ScopedLock.h"
#include "Renderer/VertexStreamList.h"

#include <d3d9.h>
#include <dao_x87.h>
#include <math.h>
#include <new>
#include <string.h>
#include <windows.h>

typedef GraphicsStructures::Array<Math::Point4f> AttributeArray;

// ConstructMorphMergeObjectTask.cpp emits both members for the mesh attribute arrays.
extern template GraphicsStructures::Array<Math::Point4f>::Array(unsigned int);
extern template void GraphicsStructures::Array<AttributeArray>::SetCapacity(unsigned int);

extern CClientOptions *g_ClientOptions;
extern Eclipse::IGraphicsInternal *g_graphics;

namespace D3DDriver
{
unsigned int GetVertexElementTypeSize(int type);
unsigned int VertexElementSizeOf(int type);
void ClearScratchTextureCache();
} // namespace D3DDriver

static inline unsigned int ToUsage(unsigned int flags)
{
    unsigned usage = (flags & 1) ? D3DUSAGE_DYNAMIC : 0;
    usage |= (flags & 4) ? D3DUSAGE_AUTOGENMIPMAP : 0;
    usage |= (flags & 2) ? D3DUSAGE_WRITEONLY : 0;
    usage |= (flags & 8) ? D3DUSAGE_RENDERTARGET : 0;
    return usage;
}

// From
// src/Rendering/0x00867FB0_D3DDriver_D3DGraphicsCapabilitiesDriver_D3DGraphicsCapabilitiesDriver.cpp
// The base destructor, emitted here as the out-of-line copy the constructor's and destructor's unwind
// funclets jump to.
// FUNCTION: 0x00867F80 Graphics::GraphicsCapabilitiesDriver::~GraphicsCapabilitiesDriver

// FUNCTION: 0x00867FB0
D3DDriver::D3DGraphicsCapabilitiesDriver::D3DGraphicsCapabilitiesDriver(D3DGraphicsDriver *driver)
    : D3DResetable(driver)
{
    capsInitialized = 0;
}

// FUNCTION: 0x00868040
void D3DDriver::D3DResetable::ReleaseForReset(IDirect3DDevice9 *device)
{
    OnDeviceLost(device);
}

// From src/Rendering/0x00868050_D3DDriver_D3DResetable_IsLost.cpp
// FUNCTION: 0x00868050
bool D3DDriver::D3DResetable::IsLost()
{
    return lost;
}

// From
// src/Rendering/0x00868060_D3DDriver_D3DGraphicsCapabilitiesDriver_D3DGraphicsCapabilitiesDriver.cpp
// FUNCTION: 0x00868060
D3DDriver::D3DGraphicsCapabilitiesDriver::~D3DGraphicsCapabilitiesDriver()
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void D3DDriver::D3DGraphicsCapabilitiesDriver::OnDeviceLost(IDirect3DDevice9 *)
{
}

// The base driver's destructor and LoadMeshFromXFile are inline in GraphicsDriver.h: the constructor's inlined base
// setup references its vftable, which emits them here.
// FUNCTION: 0x008680E0
unsigned int D3DDriver::GetPrimitiveCount(unsigned int count, D3DPRIMITIVETYPE primitiveType)
{
    switch (primitiveType)
    {
    case D3DPT_TRIANGLELIST:
        return count / 3;
    case D3DPT_TRIANGLESTRIP:
    case D3DPT_TRIANGLEFAN:
        return count - 2;
    case D3DPT_LINELIST:
        return count >> 1;
    case D3DPT_LINESTRIP:
        return count - 1;
    case D3DPT_POINTLIST:
        return count;
    default:
        return 0;
    }
}

// FUNCTION: 0x00868140 Graphics::GraphicsDriver::~GraphicsDriver
// FUNCTION: 0x00868150 Graphics::GraphicsDriver::LoadMeshFromXFile
// FUNCTION: 0x00868180 Graphics::SwapChain::~SwapChain

// FUNCTION: 0x008681B0
void D3DDriver::D3DGraphicsDriver::ClearStateValueTables() throw()
{
    for (int i = 0; i < 0x33; ++i)
        renderStateValueTable[i] = 0;
    for (int i = 0; i < 11; ++i)
        samplerStateValueTable[i] = 0;
}

// FUNCTION: 0x00868210
void D3DDriver::D3DGraphicsDriver::InitStateValueTables() throw()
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

// FUNCTION: 0x00868390
void D3DDriver::D3DGraphicsDriver::SetDevice(IDirect3DDevice9 *dev)
{
    if (device != 0)
    {
        device->Release();
    }
    device = dev;
    D3DCAPS9 caps;
    dev->GetDeviceCaps(&caps);
    capsDriver->Initialize(&caps);
    stateCache.SetDevice(device, &caps);
}

// out of line here, where the capabilities driver is a complete type; the exe's copy is folded with the +0xFC getter
// (0x0081B2C0)
Graphics::GraphicsCapabilitiesDriver *D3DDriver::D3DGraphicsDriver::GetCapabilities()
{
    return capsDriver;
}

// FUNCTION: 0x00868400
bool D3DDriver::D3DGraphicsDriver::Present()
{
    IDirect3DDevice9 *dev = device;
    HRESULT hr = dev->Present(0, 0, 0, 0);
    if (hr == 0x88760868)
        return false;
    return true;
}

// FUNCTION: 0x00868420
DisplaySettings D3DDriver::D3DGraphicsDriver::GetDisplaySettings()
{
    DisplaySettings r;
    if (parameterCopy != 0)
    {
        r.width = parameterCopy->pp.BackBufferWidth;
        r.height = parameterCopy->pp.BackBufferHeight;
    }
    else
    {
        D3DDISPLAYMODE mode;
        device->GetDisplayMode(0, &mode);
        r.width = mode.Width;
        r.height = mode.Height;
    }
    r.windowed = windowed;
    return r;
}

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

// FUNCTION: 0x00868550
void D3DDriver::D3DGraphicsDriver::GetClearColor(float *r, float *g, float *b, float *a)
{
    *r = clearRed;
    *g = clearGreen;
    *b = clearBlue;
    *a = clearAlpha;
}

// FUNCTION: 0x008685B0
void D3DDriver::D3DGraphicsDriver::SetClearDepth(float depth)
{
    clearDepth = depth;
}

// FUNCTION: 0x008685C0
void D3DDriver::D3DGraphicsDriver::SetClearStencil(unsigned int value)
{
    clearStencil = value;
}

// FUNCTION: 0x008685D0
void D3DDriver::D3DGraphicsDriver::SetScissorRect(const tagRECT *rect)
{
    device->SetScissorRect(rect);
}

// FUNCTION: 0x008685F0
void D3DDriver::D3DGraphicsDriver::Clear(unsigned int flags)
{
    D3DVIEWPORT9 vp;
    device->GetViewport(&vp);
    bool restore = false;
    if (vp.X > 0)
    {
        D3DVIEWPORT9 nvp;
        nvp.X = 0;
        nvp.Y = 0;
        nvp.Width = parameterCopy->pp.BackBufferWidth;
        nvp.Height = parameterCopy->pp.BackBufferHeight;
        nvp.MinZ = vp.MinZ;
        nvp.MaxZ = vp.MaxZ;
        device->SetViewport(&nvp);
        restore = true;
    }
    device->Clear(0, 0, flags & 7, clearColor, clearDepth, clearStencil);
    if (restore)
    {
        device->SetViewport(&vp);
    }
}

// FUNCTION: 0x008686C0
Graphics::IViewport *D3DDriver::D3DGraphicsDriver::CreateViewport()
{
    return new D3DViewport();
}

// FUNCTION: 0x00868730
void D3DDriver::D3DGraphicsDriver::BeginScene()
{
    if (!inScene)
    {
        IDirect3DDevice9 *dev = device;
        dev->BeginScene();
        inScene = true;
    }
    stateCache.UnbindTextures();
}

// FUNCTION: 0x00868760
void D3DDriver::D3DGraphicsDriver::EndScene()
{
    if (inScene)
    {
        stateCache.Flush(0);
        IDirect3DDevice9 *dev = device;
        dev->EndScene();
        inScene = false;
    }
}

// FUNCTION: 0x008687A0
bool D3DDriver::D3DGraphicsDriver::IsInScene()
{
    return inScene;
}

// FUNCTION: 0x008687B0
Graphics::VertexRenderStream *D3DDriver::D3DGraphicsDriver::CreateVertexStream(const void *data, unsigned int size,
                                                                               unsigned int flags, int frequency,
                                                                               bool instanceData, bool indexedData)
{
    unsigned int length = size;
    unsigned int usage = ToUsage(flags);
    IDirect3DVertexBuffer9 *buffer;
    device->CreateVertexBuffer(size, usage, 0, D3DPOOL_DEFAULT, &buffer, 0);

    if (data)
    {
        void *locked = 0;
        buffer->Lock(0, 0, &locked, 0);
        memcpy(locked, data, length);
        buffer->Unlock();
    }
    return new D3DVertexStreamDriver(buffer, length, usage, data, frequency, instanceData, indexedData, this);
}

// FUNCTION: 0x008688C0
void D3DDriver::D3DGraphicsDriver::DestroyStream(Graphics::RenderStream *stream)
{
    if (stream->GetStreamFlags() & 2)
        delete static_cast<D3DIndexStreamDriver *>(stream);
    else
        delete stream;
}

// FUNCTION: 0x008688E0
void D3DDriver::D3DGraphicsDriver::DrawBatch(Graphics::Batch *batch_, int instances, int offset,
                                             const D3DDriver::VertexStreamBinding *single,
                                             Graphics::IndexRenderStream *indexStreamOverride)
{
    D3DBatch *batch = static_cast<D3DBatch *>(batch_);
    if (batch->GetFlags() & 0x10)
    {
        if (batch->indexed)
        {
            DrawBatchIndexedRange(batch, batch->GetParam(), batch->GetResourceContext(), batch->GetVertexCount(),
                                  batch->GetStartIndex(), batch->GetPrimitiveCount(), instances, offset, single,
                                  indexStreamOverride);
            return;
        }
        DrawBatchRange(batch, batch->GetParam(), batch->GetPrimitiveCount(), instances, offset, single,
                       indexStreamOverride);
        return;
    }
    batch->Draw(&stateCache, instances, offset, single, indexStreamOverride);
}

// FUNCTION: 0x008689A0
void D3DDriver::D3DGraphicsDriver::DrawBatchRange(Graphics::Batch *batch, int startVertex, int primitiveCount,
                                                  int instances, int offset,
                                                  const D3DDriver::VertexStreamBinding *single,
                                                  Graphics::IndexRenderStream *indexStreamOverride)
{
    static_cast<D3DBatch *>(batch)->DrawRange(&stateCache, startVertex, primitiveCount, instances, offset, single,
                                              indexStreamOverride);
}

// FUNCTION: 0x008689E0
void D3DDriver::D3DGraphicsDriver::DrawBatchIndexedRange(Graphics::Batch *batchBase, int baseVertexIndex,
                                                         int minVertexIndex, int numVertices, int startIndex,
                                                         int primitiveCount, int instances, int offset,
                                                         const D3DDriver::VertexStreamBinding *single,
                                                         Graphics::IndexRenderStream *indexStreamOverride)
{
    D3DBatchIndex *batch = static_cast<D3DBatchIndex *>(batchBase);
    batch->DrawRange(&stateCache, baseVertexIndex, minVertexIndex, numVertices, startIndex, primitiveCount, instances,
                     offset, single, indexStreamOverride);
}

// FUNCTION: 0x00868A20
Graphics::PixelShader *D3DDriver::D3DGraphicsDriver::CreatePixelShaderFromBytecode(void *bytecode)
{
    if (device != 0)
    {
        return new D3DPixelShader(bytecode, device, this);
    }
    return 0;
}

// FUNCTION: 0x00868AB0
Graphics::PixelShader *D3DDriver::D3DGraphicsDriver::CreatePixelShaderFromSource(const ECBase::ECString &file,
                                                                                 const ECBase::ECString &entry,
                                                                                 const ECBase::ECString &profile)
{
    if (device != 0)
    {
        return new D3DPixelShader(file, entry, profile, device, this);
    }
    return 0;
}

// FUNCTION: 0x00868B40
Graphics::RenderFX *D3DDriver::D3DGraphicsDriver::CreateEffectFromMemory(const void *data, unsigned int size)
{
    if (device != 0)
    {
        return new D3DRenderFX(data, device, size);
    }
    return 0;
}

// FUNCTION: 0x00868BD0
Graphics::VertexShader *D3DDriver::D3DGraphicsDriver::CreateVertexShaderFromBytecode(void *bytecode)
{
    if (device != 0)
    {
        return new D3DVertexShader(static_cast<const DWORD *>(bytecode), device, this);
    }
    return 0;
}

// FUNCTION: 0x00868C60
Graphics::VertexShader *D3DDriver::D3DGraphicsDriver::CreateVertexShaderFromSource(const ECBase::ECString &a1,
                                                                                   const ECBase::ECString &a2,
                                                                                   const ECBase::ECString &a3)
{
    if (device != 0)
    {
        return new D3DVertexShader(a1, a2, a3, device, this);
    }
    return 0;
}

// FUNCTION: 0x00868CF0
void D3DDriver::D3DGraphicsDriver::SetPixelShader(Graphics::Shader *obj_)
{
    D3DPixelShader *obj = static_cast<D3DPixelShader *>(obj_);
    IDirect3DPixelShader9 *pixelShader = obj->GetD3DPixelShader();
    stateCache.SetPixelShader(pixelShader, false);
}

// FUNCTION: 0x00868D10
void D3DDriver::D3DGraphicsDriver::SetVertexShader(Graphics::Shader *obj)
{
    D3DVertexShader *shader = static_cast<D3DVertexShader *>(obj);
    stateCache.SetVertexShader(shader->shader, false);
}

// FUNCTION: 0x00868D30
void D3DDriver::D3DGraphicsDriver::DestroyShader(Graphics::Shader *shader_)
{
    Graphics::Shader *shader = shader_;
    if (shader->vf04() == 1)
        delete static_cast<D3DPixelShader *>(shader_);
    else
        delete shader;
}

// FUNCTION: 0x00868D50
void D3DDriver::D3DGraphicsDriver::SetVertexShaderConstantsFloat(int startRegister, const float *data, int count)
{
    device->SetVertexShaderConstantF(startRegister, data, count);
}

// FUNCTION: 0x00868D80
void D3DDriver::D3DGraphicsDriver::SetVertexShaderConstantsInt(int startRegister, int *data, int count)
{
    device->SetVertexShaderConstantI(startRegister, data, count);
}

// FUNCTION: 0x00868DB0
void D3DDriver::D3DGraphicsDriver::SetPixelShaderConstantsFloat(int startRegister, const float *data, int count)
{
    device->SetPixelShaderConstantF(startRegister, data, count);
}

// FUNCTION: 0x00868DE0
void D3DDriver::D3DGraphicsDriver::SetPixelShaderConstantsInt(int startRegister, int *data, int count)
{
    device->SetPixelShaderConstantI(startRegister, data, count);
}

// FUNCTION: 0x00868E10
void D3DDriver::D3DGraphicsDriver::SetShaderConstants(int startRegister, void *data, int count, bool vertex,
                                                      bool isFloat)
{
    if (vertex)
    {
        if (isFloat)
        {
            device->SetVertexShaderConstantF(startRegister, static_cast<const float *>(data), count);
            return;
        }
        device->SetVertexShaderConstantI(startRegister, static_cast<const int *>(data), count);
        return;
    }
    if (isFloat)
    {
        device->SetPixelShaderConstantF(startRegister, static_cast<const float *>(data), count);
        return;
    }
    device->SetPixelShaderConstantI(startRegister, static_cast<const int *>(data), count);
}

const D3DPRIMITIVETYPE D3DDriver::D3DGraphicsDriver::s_primitiveTypeToD3D[6] = {
    D3DPT_TRIANGLELIST, D3DPT_TRIANGLESTRIP, D3DPT_TRIANGLEFAN, D3DPT_LINELIST, D3DPT_LINESTRIP, D3DPT_POINTLIST};
static const D3DFORMAT s_indexFormatToD3D[2] = {D3DFMT_INDEX16, D3DFMT_INDEX32};
const D3DPOOL D3DDriver::D3DGraphicsDriver::s_poolToD3D[4] = {D3DPOOL_DEFAULT, D3DPOOL_MANAGED, D3DPOOL_SYSTEMMEM,
                                                              D3DPOOL_SCRATCH};
static const D3DRENDERSTATETYPE s_renderStateToD3D[67] = {
    D3DRS_ZENABLE,
    D3DRS_FILLMODE,
    D3DRS_SHADEMODE,
    D3DRS_ZWRITEENABLE,
    D3DRS_ALPHATESTENABLE,
    D3DRS_SRCBLEND,
    D3DRS_DESTBLEND,
    D3DRS_CULLMODE,
    D3DRS_ZFUNC,
    D3DRS_ALPHAREF,
    D3DRS_ALPHAFUNC,
    D3DRS_ALPHABLENDENABLE,
    D3DRS_FOGENABLE,
    D3DRS_FOGCOLOR,
    D3DRS_FOGTABLEMODE,
    D3DRS_FOGSTART,
    D3DRS_FOGEND,
    D3DRS_FOGDENSITY,
    D3DRS_RANGEFOGENABLE,
    D3DRS_STENCILENABLE,
    D3DRS_STENCILFAIL,
    D3DRS_STENCILZFAIL,
    D3DRS_STENCILPASS,
    D3DRS_STENCILFUNC,
    D3DRS_STENCILREF,
    D3DRS_STENCILMASK,
    D3DRS_STENCILWRITEMASK,
    D3DRS_CLIPPING,
    D3DRS_FOGVERTEXMODE,
    D3DRS_CLIPPLANEENABLE,
    D3DRS_MULTISAMPLEANTIALIAS,
    D3DRS_MULTISAMPLEMASK,
    D3DRS_COLORWRITEENABLE,
    D3DRS_BLENDOP,
    D3DRS_SCISSORTESTENABLE,
    D3DRS_SLOPESCALEDEPTHBIAS,
    D3DRS_TWOSIDEDSTENCILMODE,
    D3DRS_CCW_STENCILFAIL,
    D3DRS_CCW_STENCILZFAIL,
    D3DRS_CCW_STENCILPASS,
    D3DRS_CCW_STENCILFUNC,
    D3DRS_COLORWRITEENABLE1,
    D3DRS_COLORWRITEENABLE2,
    D3DRS_COLORWRITEENABLE3,
    D3DRS_BLENDFACTOR,
    D3DRS_SRGBWRITEENABLE,
    D3DRS_DEPTHBIAS,
    D3DRS_SEPARATEALPHABLENDENABLE,
    D3DRS_SRCBLENDALPHA,
    D3DRS_DESTBLENDALPHA,
    D3DRS_BLENDOPALPHA,
    D3DRS_WRAP0,
    D3DRS_WRAP1,
    D3DRS_WRAP2,
    D3DRS_WRAP3,
    D3DRS_WRAP4,
    D3DRS_WRAP5,
    D3DRS_WRAP6,
    D3DRS_WRAP7,
    D3DRS_WRAP8,
    D3DRS_WRAP9,
    D3DRS_WRAP10,
    D3DRS_WRAP11,
    D3DRS_WRAP12,
    D3DRS_WRAP13,
    D3DRS_WRAP14,
    D3DRS_WRAP15,
};
const D3DSAMPLERSTATETYPE D3DDriver::D3DGraphicsDriver::s_samplerStateToD3D[12] = {
    D3DSAMP_ADDRESSU,      D3DSAMP_ADDRESSV,    D3DSAMP_ADDRESSW,      D3DSAMP_MAGFILTER,
    D3DSAMP_MINFILTER,     D3DSAMP_MIPFILTER,   D3DSAMP_MIPMAPLODBIAS, D3DSAMP_MAXMIPLEVEL,
    D3DSAMP_MAXANISOTROPY, D3DSAMP_SRGBTEXTURE, D3DSAMP_ELEMENTINDEX,  D3DSAMP_BORDERCOLOR,
};

// FUNCTION: 0x00868E90
void D3DDriver::D3DGraphicsDriver::SetRenderState(int state, unsigned int value)
{
    int v;
    switch (state)
    {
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
    stateCache.SetRenderState(s_renderStateToD3D[state], v, false);
}

// FUNCTION: 0x00868F10
void D3DDriver::D3DGraphicsDriver::SetSamplerState(int sampler, int state, int value)
{
    if (sampler != -1)
    {
        int v;
        switch (state)
        {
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

// FUNCTION: 0x00868F60
void D3DDriver::D3DGraphicsDriver::SetSamplerStateUnchecked(int sampler, int state, int value)
{
    switch (state)
    {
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

// FUNCTION: 0x00868FB0
Graphics::Texture2D *D3DDriver::D3DGraphicsDriver::CreateTexture2D(int width, int height, int levels,
                                                                   unsigned int usage, int formatIndex, int pool)
{
    unsigned inputUsage = usage;
    unsigned flags = ToUsage(inputUsage);
    flags &= ~D3DUSAGE_DYNAMIC;
    D3DPOOL d3dPool = s_poolToD3D[pool];
    unsigned renderTarget = inputUsage & 8;
    if (renderTarget)
    {
        d3dPool = D3DPOOL_DEFAULT;
        pool = 0;
    }
    if (d3dPool == D3DPOOL_DEFAULT && !renderTarget)
        flags |= D3DUSAGE_DYNAMIC;
    D3DFORMAT d3dFormat = s_formatToD3D[formatIndex];
    IDirect3DTexture9 *texture;
    device->CreateTexture(width, height, levels, flags, d3dFormat, d3dPool, &texture, 0);
    if (!texture)
    {
        return 0;
    }
    unsigned elementSize = s_formatElementSize[formatIndex];
    D3DTexture2D *result = new D3DTexture2D(texture, width, height, levels, flags, d3dFormat, elementSize, pool, this);
    result->SetFormat(formatIndex);
    return result;
}

// FUNCTION: 0x008690F0
Graphics::TextureVolume *D3DDriver::D3DGraphicsDriver::CreateVolumeTextureFromMemory(
    unsigned int width, unsigned int height, unsigned int depth, unsigned int mips, unsigned int flags, int formatIndex,
    const void *data, unsigned int dataSize)
{
    IDirect3DVolumeTexture9 *tex;
    D3DCOLOR colorKey = ToUsage(flags);
    D3DFORMAT d3dFmt = s_formatToD3D[formatIndex];
    D3DXCreateVolumeTextureFromFileInMemoryEx(device, data, dataSize, width, height, depth, mips, flags, d3dFmt,
                                              D3DPOOL_MANAGED, D3DX_DEFAULT, D3DX_DEFAULT, colorKey, 0, 0, &tex);
    unsigned elemSize = s_formatElementSize[formatIndex];
    D3DTextureVolume *obj = new D3DTextureVolume(tex, width, height, depth, mips, d3dFmt, elemSize, this);
    obj->SetFormat(formatIndex);
    return obj;
}

// FUNCTION: 0x00869200
Graphics::Texture2D *D3DDriver::D3DGraphicsDriver::CreateTextureFromMemory(const void *data, unsigned int size)
{
    int w = textureLoadWidth < 0 ? D3DX_DEFAULT_NONPOW2 : textureLoadWidth;
    int h = textureLoadHeight < 0 ? D3DX_DEFAULT_NONPOW2 : textureLoadHeight;

    textureLoadWidth = -1;
    textureLoadHeight = -1;
    IDirect3DTexture9 *tex = 0;
    if (D3DXCreateTextureFromFileInMemoryEx(device, data, size, w, h, 1, 0, D3DFMT_UNKNOWN, D3DPOOL_MANAGED,
                                            D3DX_DEFAULT, D3DX_DEFAULT, 0, 0, 0, &tex) < 0)
        return 0;
    IDirect3DSurface9 *surf;
    tex->GetSurfaceLevel(0, &surf);
    D3DSURFACE_DESC desc;
    surf->GetDesc(&desc);
    int value;
    switch (desc.Format)
    {
    case D3DFMT_A8B8G8R8:
        value = 7;
        break;
    case D3DFMT_X8B8G8R8:
        value = 8;
        break;
    case D3DFMT_A8R8G8B8:
        value = 3;
        break;
    case D3DFMT_X8R8G8B8:
        value = 4;
        break;
    case D3DFMT_R8G8B8:
        value = 2;
        break;
    default:
        surf->Release();
        tex->Release();
        return 0;
    }
    D3DTexture2D *obj = new D3DTexture2D(tex, desc.Width, desc.Height, 0, 0, desc.Format, 4, 1, this);
    obj->SetFormat(value);
    return obj;
}

// FUNCTION: 0x008693C0
Graphics::TextureCubeMap *D3DDriver::D3DGraphicsDriver::CreateTextureCubeMap(unsigned int edge, unsigned int levels,
                                                                             unsigned int flags, unsigned int fmt,
                                                                             unsigned int pool)
{
    unsigned usage = ToUsage(flags);
    D3DFORMAT format = s_formatToD3D[fmt];
    D3DPOOL d3dPool = s_poolToD3D[pool];
    if (flags & 8)
        d3dPool = D3DPOOL_DEFAULT;
    IDirect3DCubeTexture9 *tex;
    device->CreateCubeTexture(edge, levels, usage, format, d3dPool, &tex, 0);
    unsigned bpp = s_formatElementSize[fmt];
    D3DTextureCubeMap *result = new D3DTextureCubeMap(tex, edge, levels, usage, format, bpp, pool, this);
    result->SetFormat(fmt);
    return result;
}

// FUNCTION: 0x008694D0
Graphics::TextureVolume *D3DDriver::D3DGraphicsDriver::CreateVolumeTexture(unsigned int width, unsigned int height,
                                                                           unsigned int depth, unsigned int levels,
                                                                           unsigned int usage, int format)
{
    IDirect3DVolumeTexture9 *d3dTex;
    unsigned int bits = ToUsage(usage);
    D3DFORMAT d3dFmt = s_formatToD3D[format];
    device->CreateVolumeTexture(width, height, depth, levels, bits, d3dFmt, D3DPOOL_MANAGED, &d3dTex, 0);
    unsigned elementSize = s_formatElementSize[format];
    D3DTextureVolume *obj = new D3DTextureVolume(d3dTex, width, height, depth, levels, d3dFmt, elementSize, this);
    obj->SetFormat(format);
    return obj;
}

// FUNCTION: 0x008695D0
void D3DDriver::D3DGraphicsDriver::DestroyTexture(Graphics::TextureInternal *texture_)
{
    Graphics::TextureInternal *texture = texture_;
    if (texture)
    {
        if (texture->GetKind() == 1)
        {
            delete texture;
        }
        else if (texture->GetKind() == 2)
        {
            delete texture;
        }
        else
        {
            delete texture;
        }
    }
}

// FUNCTION: 0x00869610
Graphics::RenderTarget *D3DDriver::D3DGraphicsDriver::CreateBackBufferRenderTarget(int index, int a2)
{
    IDirect3DSurface9 *backBuffer;
    IDirect3DSurface9 *depth;
    device->GetBackBuffer(0, index, D3DBACKBUFFER_TYPE_MONO, &backBuffer);
    HRESULT hr = device->GetDepthStencilSurface(&depth);
    if (hr == D3DERR_NOTFOUND)
        depth = 0;
    return new D3DRenderTarget(backBuffer, depth, true, this, true, index);
}

// FUNCTION: 0x008696E0
Graphics::RenderTarget *D3DDriver::D3DGraphicsDriver::CreateTextureRenderTarget(Graphics::TextureInternal *texture,
                                                                                int depthMode, int formatIndex)
{
    D3DTexture2D *tex = static_cast<D3DTexture2D *>(texture);
    if (!tex)
        return 0;
    if (tex->GetKind() != 1)
        return 0;
    IDirect3DTexture9 *native = static_cast<IDirect3DTexture9 *>(tex->GetBaseTexture());
    IDirect3DSurface9 *surface = 0;
    if (native->GetSurfaceLevel(0, &surface) < 0)
        return 0;
    IDirect3DSurface9 *depth = 0;
    switch (depthMode)
    {
    case 1: {
        device->GetDepthStencilSurface(&depth);
        D3DSURFACE_DESC desc;
        depth->GetDesc(&desc);
        if (desc.MultiSampleType != D3DMULTISAMPLE_NONE)
        {
            depth->Release();
            depth = 0;
        }
        break;
    }
    case 2: {
        int width = tex->GetWidth();
        int height = tex->GetHeight();
        D3DFORMAT format = s_formatToD3D[formatIndex];
        if (device->CreateDepthStencilSurface(width, height, format, D3DMULTISAMPLE_NONE, 0, TRUE, &depth, 0) < 0)
            depth = 0;
        break;
    }
    default:
        depth = 0;
        break;
    }
    D3DRenderTarget *target = new D3DRenderTarget(surface, depth, depthMode != 2, this, 0, tex, 0);
    target->depthMode = depthMode;
    return target;
}

// FUNCTION: 0x00869840
void D3DDriver::D3DGraphicsDriver::StretchRect(Graphics::RenderTarget *src, Graphics::RenderTarget *dst,
                                               const tagRECT *srcRect, const tagRECT *dstRect, int filter)
{
    device->StretchRect(static_cast<D3DRenderTarget *>(src)->GetColorSurface(), srcRect,
                        static_cast<D3DRenderTarget *>(dst)->GetColorSurface(), dstRect,
                        static_cast<D3DTEXTUREFILTERTYPE>(samplerStateValueTable[filter]));
}

// FUNCTION: 0x00869890
void D3DDriver::D3DGraphicsDriver::SetTexture(Graphics::TextureInternal *texture, int stage)
{
    if (texture != 0)
    {
        texture->BindToStage(stage);
        return;
    }
    stateCache.SetTexture(stage, 0, false);
}

// FUNCTION: 0x008698C0
void D3DDriver::D3DGraphicsDriver::UpdateTexture(Graphics::Texture2D *src, Graphics::Texture2D *dst)
{
    device->UpdateTexture(static_cast<D3DTexture2D *>(src)->GetBaseTexture(),
                          static_cast<D3DTexture2D *>(dst)->GetBaseTexture());
}

// FUNCTION: 0x00869900
void D3DDriver::D3DGraphicsDriver::CopyBackBufferToSurface(Graphics::RenderTarget *target, int index)
{
    D3DRenderTarget *surface = static_cast<D3DRenderTarget *>(target);
    if (surface)
    {
        IDirect3DSurface9 *backBuffer;
        device->GetBackBuffer(0, index, D3DBACKBUFFER_TYPE_MONO, &backBuffer);
        IDirect3DSurface9 *dst = surface->GetColorSurface();
        device->StretchRect(backBuffer, 0, dst, 0, D3DTEXF_NONE);
        backBuffer->Release();
    }
}

const D3DFORMAT D3DDriver::D3DGraphicsDriver::s_formatToD3D[42] = {
    D3DFMT_INDEX16,
    D3DFMT_INDEX32,
    D3DFMT_R8G8B8,
    D3DFMT_A8R8G8B8,
    D3DFMT_X8R8G8B8,
    D3DFMT_A8,
    D3DFMT_A2B10G10R10,
    D3DFMT_A8B8G8R8,
    D3DFMT_X8B8G8R8,
    D3DFMT_G16R16,
    D3DFMT_A2R10G10B10,
    D3DFMT_A16B16G16R16,
    D3DFMT_L8,
    D3DFMT_L16,
    D3DFMT_A8L8,
    D3DFMT_V8U8,
    D3DFMT_Q8W8V8U8,
    D3DFMT_V16U16,
    D3DFMT_Q16W16V16U16,
    D3DFMT_CxV8U8,
    D3DFMT_X8L8V8U8,
    D3DFMT_A2W10V10U10,
    D3DFMT_DXT1,
    D3DFMT_DXT2,
    D3DFMT_DXT3,
    D3DFMT_DXT4,
    D3DFMT_DXT5,
    D3DFMT_D32,
    D3DFMT_D24S8,
    D3DFMT_D24X8,
    D3DFMT_VERTEXDATA,
    D3DFMT_R16F,
    D3DFMT_G16R16F,
    D3DFMT_A16B16G16R16F,
    D3DFMT_R32F,
    D3DFMT_G32R32F,
    D3DFMT_A32B32G32R32F,
    D3DFMT_A4R4G4B4,
    D3DFMT_FORCE_DWORD,
    D3DFMT_FORCE_DWORD,
    static_cast<D3DFORMAT>(MAKEFOURCC('A', 'T', 'I', '2')),
    D3DFMT_UNKNOWN,
};

const unsigned int D3DDriver::D3DGraphicsDriver::s_formatElementSize[41] = {
    2, 4, 4,  4,  4,  1,  4, 4, 4, 4, 4, 8, 1, 2, 2, 2,  4, 4,  8, 2, 4,
    4, 8, 16, 16, 16, 16, 4, 4, 4, 0, 2, 4, 8, 4, 8, 32, 2, 16, 8, 16};

// FUNCTION: 0x00869960
void D3DDriver::D3DGraphicsDriver::DestroyBatch(Graphics::Batch *batch)
{
    delete batch;
}

// FUNCTION: 0x00869980
void D3DDriver::D3DGraphicsDriver::UnbindRenderTarget(unsigned int index)
{
    device->SetRenderTarget(index, 0);
}

namespace D3DDriver
{
int s_vertexElementTypeSizes[17] = {4, 8, 12, 16, 4, 4, 4, 8, 4, 4, 8, 4, 8, 4, 4, 4, 8};

} // namespace D3DDriver

// FUNCTION: 0x008699E0
unsigned int D3DDriver::GetVertexElementTypeSize(int type)
{
    return s_vertexElementTypeSizes[type];
}

// FUNCTION: 0x008699F0
unsigned int D3DDriver::D3DGraphicsDriver::PackColor(const float *color)
{
    int a = DAO_FloatToInt(color[3]);
    int r = DAO_FloatToInt(color[0]);
    int g = DAO_FloatToInt(color[1]);
    int b = DAO_FloatToInt(color[2]);
    return ((((r & 0xff) | (a << 8)) << 8 | (g & 0xff)) << 8) | (b & 0xff);
}

// FUNCTION: 0x00869A60
bool D3DDriver::D3DGraphicsDriver::HasDisplaySettingsChanged(const CreationParameters *settings)
{
    const CreationParameters *p = parameterCopy;
    if (settings->adapter == p->adapter && settings->type == p->type && settings->behavior == p->behavior)
        return false;
    return true;
}

// FUNCTION: 0x00869A90
bool D3DDriver::D3DGraphicsDriver::ToggleFullscreen()
{
    windowed = (windowed == false);
    CreationParameters settings = *parameterCopy;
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
    if (nowWindowed != 0)
    {
        left = windowedRect.left;
        top = windowedRect.top;
        right = windowedRect.right;
        bottom = windowedRect.bottom;
    }
    else
    {
        left = fullscreenRect.left;
        top = fullscreenRect.top;
        right = fullscreenRect.right;
        bottom = fullscreenRect.bottom;
    }
    int w = right - left;
    int h = bottom - top;
    if (w > 0 && h > 0)
    {
        mode[5] = 2;
        settings.pp.BackBufferWidth = w;
        settings.pp.BackBufferHeight = h;
    }
    else
    {
        mode[5] = 0;
    }
    return manager->FindBestCreationParameters(&settings, &settings, mode, hwnd, this, true);
}

// FUNCTION: 0x00869B90
bool D3DDriver::D3DGraphicsDriver::SetDisplaySettings(const CreationParameters *settings)
{
    delete parameterCopy;
    parameterCopy = new CreationParameters;
    *parameterCopy = *settings;
    return true;
}

// FUNCTION: 0x00869BD0
void D3DDriver::D3DGraphicsDriver::ApplyWindowStyle()
{
    if (windowed)
    {
        SetWindowLongW(hwnd, GWL_STYLE, windowStyle);
    }
    else
    {
        SetWindowLongW(hwnd, GWL_STYLE, WS_POPUP | WS_VISIBLE | WS_SYSMENU);
    }
    bool ok = g_graphics->IsGameRenderingEnabled();
    if (ok)
    {
        ShowWindow(hwnd, SW_SHOW);
    }
}

// FUNCTION: 0x00869C30
void D3DDriver::D3DGraphicsDriver::SetGammaRamp(const unsigned short *red, const unsigned short *green,
                                                const unsigned short *blue)
{
    if (device != 0)
    {
        D3DGAMMARAMP ramp;
        memcpy(ramp.red, red, sizeof(ramp.red));
        memcpy(ramp.green, green, sizeof(ramp.green));
        memcpy(ramp.blue, blue, sizeof(ramp.blue));
        device->SetGammaRamp(0, 0, &ramp);
    }
}

// FUNCTION: 0x00869CC0
Renderer::IUmbraRenderer *D3DDriver::D3DGraphicsDriver::GetUmbraRenderer()
{
    if (umbraRenderer == 0)
    {
        umbraRenderer = new D3DUmbraRenderer(device, this);
    }
    return umbraRenderer;
}

// FUNCTION: 0x00869D40
void D3DDriver::D3DGraphicsDriver::DestroyUmbraRenderer(Renderer::IUmbraRenderer *renderer)
{
    delete umbraRenderer;
    umbraRenderer = 0;
}

// FUNCTION: 0x00869D70
void D3DDriver::D3DGraphicsDriver::FlushUmbraLines()
{
    if (umbraRenderer != 0)
        umbraRenderer->FlushLines();
}

// From src/Rendering/0x00869DA0_D3DDriver_D3DSwapChain_D3DSwapChain.cpp
// FUNCTION: 0x00869DA0
D3DDriver::D3DSwapChain::D3DSwapChain(IDirect3DSwapChain9 *sc, D3DGraphicsDriver *drv, HWND wnd,
                                      IDirect3DSurface9 *depth, bool flag)
    : D3DResetable(drv)
{
    d3dSwapChain = sc;
    hwnd = wnd;
    driver2 = drv;
    depthStencil = depth;
    flag25 = flag;
    sc->GetBackBuffer(0, D3DBACKBUFFER_TYPE_MONO, &backBuffer);
    hasDepthStencil = depthStencil != 0;
}

// From src/Rendering/0x00869E60_D3DDriver_D3DSwapChain_D3DSwapChain.cpp
// FUNCTION: 0x00869E60
D3DDriver::D3DSwapChain::~D3DSwapChain()
{
    if (depthStencil != 0)
    {
        depthStencil->Release();
    }
    if (backBuffer != 0)
    {
        backBuffer->Release();
    }
    if (d3dSwapChain != 0)
    {
        d3dSwapChain->Release();
    }
}

// FUNCTION: 0x00869F20
unsigned int D3DDriver::VertexElementSizeOf(int type)
{
    return GetVertexElementTypeSize(type);
}

// FUNCTION: 0x00869F30
Graphics::SwapChain *D3DDriver::D3DGraphicsDriver::CreateSwapChain(HWND hwnd, int width, int height,
                                                                   bool useDepthStencil, int, bool copyBackBuffer)
{
    D3DSURFACE_DESC desc;
    D3DPRESENT_PARAMETERS pp = {};
    IDirect3DSwapChain9 *swap;
    IDirect3DDevice9 *dev = device;
    IDirect3DSurface9 *backBuffer;
    IDirect3DSurface9 *depth;
    pp.BackBufferWidth = width;
    pp.BackBufferHeight = height;
    dev->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &backBuffer);
    backBuffer->GetDesc(&desc);
    backBuffer->Release();
    pp.BackBufferFormat = desc.Format;
    pp.BackBufferCount = 0;
    pp.MultiSampleType = desc.MultiSampleType;
    pp.MultiSampleQuality = desc.MultiSampleQuality;
    D3DSWAPEFFECT effect = copyBackBuffer == true ? D3DSWAPEFFECT_COPY : D3DSWAPEFFECT_DISCARD;
    pp.hDeviceWindow = hwnd;
    pp.PresentationInterval = D3DPRESENT_INTERVAL_DEFAULT;
    depth = 0;
    pp.SwapEffect = effect;
    pp.Windowed = TRUE;
    if (useDepthStencil)
    {
        pp.EnableAutoDepthStencil = TRUE;
        pp.AutoDepthStencilFormat = D3DFMT_D24S8;
        device->CreateDepthStencilSurface(width, height, D3DFMT_D24S8, desc.MultiSampleType,
                                          desc.MultiSampleQuality, TRUE, &depth, 0);
    }
    device->CreateAdditionalSwapChain(&pp, &swap);
    return new D3DSwapChain(swap, this, hwnd, depth, copyBackBuffer);
}

// FUNCTION: 0x0086A0C0
Graphics::SwapChain *D3DDriver::D3DGraphicsDriver::CreateDefaultSwapChain(bool p)
{
    if (device != 0)
    {
        IDirect3DSwapChain9 *sc = 0;
        IDirect3DSurface9 *ds;
        device->GetSwapChain(0, &sc);
        device->GetDepthStencilSurface(&ds);
        return new D3DSwapChain(sc, this, 0, ds, p);
    }
    return 0;
}

// FUNCTION: 0x0086A180 GraphicsStructures::Array<Math::Point4f>::PushBack

// FUNCTION: 0x0086A210 D3DDriver::D3DIndexStream::GetSizeInBytes

// From
// src/Rendering/0x0086A220_D3DDriver_D3DIndexStreamDriver_D3DIndexStreamDriver.cpp
// FUNCTION: 0x0086A220
D3DDriver::D3DIndexStreamDriver::D3DIndexStreamDriver(IDirect3DIndexBuffer9 *buffer, unsigned int size,
                                                      unsigned int usageFlags, D3DFORMAT fmt, const void *initial,
                                                      D3DGraphicsDriver *driver)
    : D3DIndexStream(size, fmt), D3DResetable(driver)
{
    locked = false;
    indexBuffer = buffer;
    usage = usageFlags;
    char *dst = static_cast<char *>(::operator new(size));
    shadowCopy = dst;
    if (initial != 0)
    {
        memcpy(dst, initial, size);
        lockState.shadowCopyStale = false;
    }
    else
    {
        memset(dst, 0, size);
    }
    streamFlags = 10;
    shadow40 = 0;
    shadow44 = 0;
    shadow48 = 0;
}

// From
// src/Rendering/0x0086A330_D3DDriver_D3DIndexStreamDriver_D3DIndexStreamDriver.cpp
// FUNCTION: 0x0086A330
inline D3DDriver::D3DIndexStreamDriver::~D3DIndexStreamDriver()
{
    IDirect3DIndexBuffer9 *buffer = indexBuffer;
    buffer->Release();
    operator delete(shadowCopy);
}

// folded in the exe with Stub::GetDword_0x3C (0x004F6A90)
char *D3DDriver::D3DIndexStreamDriver::GetShadowCopy()
{
    return shadowCopy;
}

// folded in the exe with Stub::GetDword_0x34 (0x00A53690)
IDirect3DIndexBuffer9 *D3DDriver::D3DIndexStreamDriver::GetD3DIndexBuffer()
{
    return indexBuffer;
}

// folded in the exe with D3DVertexStreamDriver::OnDeviceLost (0x0086FF60)
void D3DDriver::D3DIndexStreamDriver::OnDeviceLost(IDirect3DDevice9 *)
{
    IDirect3DIndexBuffer9 *ib = indexBuffer;
    lost = true;
    if (ib != 0)
    {
        ib->Release();
    }
    indexBuffer = 0;
}

// FUNCTION: 0x0086A3F0
Graphics::IndexRenderStream *D3DDriver::D3DGraphicsDriver::CreateIndexStream(const void *initial, unsigned int size,
                                                                             unsigned int flags, unsigned int fmtIndex)
{
    D3DFORMAT fmt = s_indexFormatToD3D[fmtIndex];
    unsigned int usage = ToUsage(flags);
    IDirect3DIndexBuffer9 *ib;
    device->CreateIndexBuffer(size, usage, fmt, D3DPOOL_DEFAULT, &ib, 0);
    if (initial != 0)
    {
        void *locked = 0;
        ib->Lock(0, 0, &locked, 0);
        memcpy(locked, initial, size);
        ib->Unlock();
    }
    return new D3DIndexStreamDriver(ib, size, usage, fmt, initial, this);
}

// FUNCTION: 0x0086A500
void D3DDriver::D3DGraphicsDriver::UpdateAspectCorrection()
{
    float correction = 1.0f;
    bool disabled = g_ClientOptions && g_ClientOptions->disableAspectRatioCorrection.Get() != 0;
    const CreationParameters *settings = parameterCopy;
    if (settings != 0 && settings->pp.Windowed == 0 && !disabled)
    {
        DEVMODEW displayMode;
        displayMode.dmSize = sizeof(displayMode);
        displayMode.dmDriverExtra = 0;
        BOOL found = EnumDisplaySettingsW(NULL, ENUM_REGISTRY_SETTINGS, &displayMode);
        if (found != 0 && (displayMode.dmFields & DM_PELSWIDTH) != 0 && (displayMode.dmFields & DM_PELSHEIGHT) != 0)
        {
            unsigned w = parameterCopy->pp.BackBufferWidth;
            unsigned h = parameterCopy->pp.BackBufferHeight;
            if ((displayMode.dmFields & DM_DISPLAYORIENTATION) != 0)
            {
                if (displayMode.dmOrientation == 0 || displayMode.dmOrientation == 2)
                    correction = (static_cast<float>(displayMode.dmPelsWidth) / w) /
                                 (static_cast<float>(displayMode.dmPelsHeight) / h);
                else
                    correction = (static_cast<float>(displayMode.dmPelsHeight) / h) /
                                 (static_cast<float>(displayMode.dmPelsWidth) / w);
            }
            else
            {
                correction = (static_cast<float>(displayMode.dmPelsWidth) / w) /
                             (static_cast<float>(displayMode.dmPelsHeight) / h);
            }
        }
    }
    float d = 1.0f - correction;
    d = fabs(d);
    if (d > 0.05f)
        aspectCorrection = correction;
    else
        aspectCorrection = 1.0f;
}

// FUNCTION: 0x0086A710
Graphics::Batch *D3DDriver::D3DGraphicsDriver::CreateBatch(ECBase::ECDynArray<Renderer::VertexStreamEntry> *streamList,
                                                           unsigned int vertexCount, unsigned int primitiveType,
                                                           unsigned int firstVertex,
                                                           GraphicsStructures::VertexElement *declarationElements, int)
{
    typedef ECBase::ECDynArray<Renderer::VertexStreamEntry> Streams;
    Streams &streams = *streamList;
    D3DBatch *batch = 0;
    Graphics::VertexStreamMask mask;
    unsigned usage, texcoords;
    unsigned char colors;
    GraphicsStructures::GetVertexElementMasks(declarationElements, &usage, &texcoords, &colors);
    mask.SetUsage(usage);
    mask.SetTexCoords(texcoords);
    mask.SetColors(colors);
    D3DPRIMITIVETYPE type = s_primitiveTypeToD3D[primitiveType];
    unsigned primitiveCount = GetPrimitiveCount(vertexCount, type);
    D3DVertexDeclaration *declaration = new D3DVertexDeclaration(declarationElements, device, this);
    batch = new D3DBatch(4, primitiveCount, type, firstVertex, declaration, false);
    batch->vertexStreamMask = mask;
    unsigned streamCount = streams.InlineSize();
    for (unsigned i = 0; i < streamCount; ++i)
    {
        batch->AddVertexStream(streams[i].stream, streams[i].offset, streams[i].byteOffset, streams[i].stride, false);
    }
    return batch;
}

// FUNCTION: 0x0086A950
Graphics::Batch *D3DDriver::D3DGraphicsDriver::CreateBatchWithPrimitive(
    ECBase::ECDynArray<Renderer::VertexStreamEntry> *streamList, int count, int primitive, int, int firstVertex,
    GraphicsStructures::VertexElement *declarationElements, int)
{
    typedef ECBase::ECDynArray<Renderer::VertexStreamEntry> Streams;
    Streams &streams = *streamList;
    Graphics::VertexStreamMask mask;
    unsigned usage, texcoords;
    unsigned char colors;
    GraphicsStructures::GetVertexElementMasks(declarationElements, &usage, &texcoords, &colors);
    mask.SetUsage(usage);
    mask.SetTexCoords(texcoords);
    mask.SetColors(colors);
    D3DPRIMITIVETYPE type = s_primitiveTypeToD3D[primitive];
    unsigned primitiveCount = GetPrimitiveCount(count, type);
    D3DVertexDeclaration *declaration = new D3DVertexDeclaration(declarationElements, device, this);
    D3DBatch *batch = new D3DBatch(0x16, primitiveCount, type, firstVertex, declaration, false);
    batch->vertexStreamMask = mask;
    unsigned streamCount = streams.InlineSize();
    for (unsigned i = 0; i < streamCount; ++i)
    {
        batch->AddVertexStream(streams[i].stream, streams[i].offset, streams[i].byteOffset, streams[i].stride, false);
    }
    return batch;
}

// FUNCTION: 0x0086AB90
Graphics::Batch *D3DDriver::D3DGraphicsDriver::CreateIndexedBatch(
    Graphics::RenderStream *indexBuffer, ECBase::ECDynArray<Renderer::VertexStreamEntry> *streamList,
    unsigned int indexCount, unsigned int primitiveType, int firstVertex, int startIndex, int minVertexIndex,
    GraphicsStructures::VertexElement *declarationElements, int vertexCount, int, bool alternateType)
{
    typedef ECBase::ECDynArray<Renderer::VertexStreamEntry> Streams;
    Streams &streams = *streamList;
    D3DBatchIndex *batch = 0;
    Graphics::VertexStreamMask mask;
    unsigned usage, texcoords;
    unsigned char colors;
    GraphicsStructures::GetVertexElementMasks(declarationElements, &usage, &texcoords, &colors);
    mask.SetUsage(usage);
    mask.SetTexCoords(texcoords);
    mask.SetColors(colors);
    D3DPRIMITIVETYPE type = s_primitiveTypeToD3D[primitiveType];
    unsigned primitiveCount = GetPrimitiveCount(indexCount, type);
    D3DVertexDeclaration *declaration = new D3DVertexDeclaration(declarationElements, device, this);
    int typeTag = alternateType ? 0x17 : 2;
    batch = new D3DBatchIndex(typeTag, primitiveCount, type, firstVertex, vertexCount, startIndex, minVertexIndex,
                              declaration);
    batch->vertexStreamMask = mask;
    unsigned streamCount = streams.InlineSize();
    for (unsigned i = 0; i < streamCount; ++i)
    {
        batch->AddVertexStream(streams[i].stream, streams[i].offset, streams[i].byteOffset, streams[i].stride, false);
    }
    batch->SetIndexStream(indexBuffer);
    return batch;
}

// FUNCTION: 0x0086ADF0
bool D3DDriver::D3DGraphicsDriver::SetDisplayMode(int *width, int *height, bool windowed)
{
    this->windowed = windowed;
    CreationParameters copy = *parameterCopy;
    int t[15];
    t[0] = 1;
    t[2] = 1;
    t[3] = 0;
    t[6] = 0;
    t[13] = 0;
    t[14] = 0;
    copy.pp.Windowed = windowed;
    copy.pp.BackBufferWidth = *width;
    t[1] = 2;
    t[4] = 2;
    t[7] = 2;
    t[8] = 2;
    t[9] = 2;
    t[10] = 2;
    t[11] = 2;
    t[12] = 2;
    t[5] = 2;
    copy.pp.BackBufferHeight = *height;
    bool result = manager->FindBestCreationParameters(&copy, &copy, t, hwnd, this, true);
    *width = copy.pp.BackBufferWidth;
    *height = copy.pp.BackBufferHeight;
    HWND desk = GetDesktopWindow();
    RECT rc;
    GetClientRect(desk, &rc);
    SetWindowPos(hwnd, HWND_NOTOPMOST, (rc.right - *width - rc.left) / 2, (rc.bottom - *height - rc.top) / 2, 0, 0,
                 SWP_NOSIZE);
    stateCache.Reset(this);
    UpdateAspectCorrection();
    return result;
}

// FUNCTION: 0x0086AF30
void D3DDriver::D3DGraphicsDriver::ReleaseResetables(bool unused)
{
    unsigned int count = resetables.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        resetables[i]->OnDeviceLost(device);
    }
    ApplyWindowStyle();
}

// FUNCTION: 0x0086AFB0
void D3DDriver::D3DGraphicsDriver::RestoreResetables()
{
    if (device != 0)
    {
        unsigned int count = resetables.size();
        for (unsigned int i = 0; i < count; ++i)
        {
            D3DResetable *resource = resetables[i];
            resource->OnDeviceReset(device);
        }
        stateCache.Reset(this);
    }
}

// FUNCTION: 0x0086B030
bool D3DDriver::D3DGraphicsDriver::ResetDevice()
{
    IDirect3DDevice9 *dev = device;
    inScene = false;
    if (dev == 0)
        return false;
    Multithreading::ScopedLock lock(&resetablesMutex, false);
    lock.Lock(-1);
    unsigned n = resetables.InlineSize();
    for (unsigned i = 0; i < n; ++i)
    {
        D3DResetable *r = resetables[i];
        r->ReleaseForReset(device);
    }
    if (umbraRenderer != 0)
        umbraRenderer->ReleaseResources(device);
    HRESULT hr = dev->TestCooperativeLevel();
    while (hr != D3DERR_DEVICENOTRESET && hr != D3D_OK)
    {
        Sleep(100);
        hr = dev->TestCooperativeLevel();
    }
    CreationParameters *params = parameterCopy;
    dev->Reset(&params->pp);
    OnDeviceReset(dev);
    unsigned m = resetables.InlineSize();
    for (unsigned j = 0; j < m; ++j)
    {
        D3DResetable *r = resetables[j];
        r->OnDeviceReset(device);
    }
    lock.Unlock();
    if (umbraRenderer != 0)
        umbraRenderer->RecreateQueries(device);
    stateCache.Reset(this);
    ApplyWindowStyle();
    return true;
}

// folded in the exe with Stub::DeleteObject (0x00869960)
void D3DDriver::D3DGraphicsDriver::DestroySwapChain(Graphics::SwapChain *swapChain)
{
    delete swapChain;
}

// folded in the exe with Stub::DeleteObject (0x00869960)
void D3DDriver::D3DGraphicsDriver::DestroyViewport(Graphics::IViewport *viewport)
{
    delete viewport;
}

// folded in the exe with Stub::DeleteObject (0x00869960)
void D3DDriver::D3DGraphicsDriver::DestroyRenderTarget(Graphics::RenderTarget *target)
{
    delete target;
}

// FUNCTION: 0x0086B220 GraphicsStructures::Array<GraphicsStructures::Array<Math::Point4f> >::PushBack

// From
// src/Rendering/0x0086B330_D3DDriver_D3DGraphicsDriver_UnregisterResetable.cpp
// FUNCTION: 0x0086B330
void D3DDriver::D3DGraphicsDriver::UnregisterResetable(D3DResetable *resetable)
{
    resetablesMutex.Lock(-1);
    resetables.RemoveValue(resetable);
    resetablesMutex.Unlock();
}

inline D3DDriver::D3DStateCache::~D3DStateCache()
{
}

// FUNCTION: 0x0086B360 D3DDriver::D3DDeviceStateCache::~D3DDeviceStateCache

// FUNCTION: 0x0086B370
D3DDriver::D3DGraphicsDriver::~D3DGraphicsDriver()
{
    if (capsDriver != 0)
    {
        delete capsDriver;
    }
    delete parameterCopy;
    ClearScratchTextureCache();
    unsigned int count = resetables.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        resetables[i]->OnDeviceLost(device);
        resetables[i]->registered = false;
    }
    if (device != 0)
    {
        while (device->Release() != 0)
        {
        }
    }
}

// FUNCTION: 0x0086B4B0
inline void D3DDriver::D3DGraphicsDriver::SetResetFailed(bool failed)
{
    resetFailed = failed;
}

// FUNCTION: 0x0086B4C0 D3DDriver::D3DGraphicsDriver::GetResetFailed

// FUNCTION: 0x0086B4D0
inline HWND D3DDriver::D3DGraphicsDriver::GetWindowHandle()
{
    return hwnd;
}

// FUNCTION: 0x0086B4E0
inline void D3DDriver::D3DGraphicsDriver::SetTextureLoadSize(int width, int height)
{
    textureLoadWidth = width;
    textureLoadHeight = height;
}

// FUNCTION: 0x0086B500
inline IDirect3DDevice9 *D3DDriver::D3DGraphicsDriver::GetDevice()
{
    return device;
}

// FUNCTION: 0x0086B510
inline void D3DDriver::D3DGraphicsDriver::SetMaxAnisotropy(int value)
{
    maxAnisotropy = value;
}

// FUNCTION: 0x0086B520
inline int D3DDriver::D3DGraphicsDriver::GetMaxAnisotropy()
{
    return maxAnisotropy;
}

// FUNCTION: 0x0086B530
inline float D3DDriver::D3DGraphicsDriver::GetAspectCorrection()
{
    return aspectCorrection;
}

// FUNCTION: 0x0086B560
void D3DDriver::D3DGraphicsDriver::QueryTextureFilterSupport()
{
    if (device)
    {
        D3DCAPS9 caps;
        (*(IDirect3DDevice9 *volatile *)&device)->GetDeviceCaps(&caps);
        unsigned int f = caps.TextureFilterCaps;
        if (!(f & D3DPTFILTERCAPS_MAGFLINEAR))
            unsupportedFilterFlags |= 2;
        if (!(f & D3DPTFILTERCAPS_MAGFANISOTROPIC))
            unsupportedFilterFlags |= 4;
        unsigned int b10 = 0x10, b20 = 0x20;
        if (!(f & D3DPTFILTERCAPS_MINFLINEAR))
            unsupportedFilterFlags |= b10;
        if (!(f & D3DPTFILTERCAPS_MINFANISOTROPIC))
            unsupportedFilterFlags |= b20;
        if (!(f & D3DPTFILTERCAPS_MIPFLINEAR))
            unsupportedFilterFlags |= 0x80;
        unsupportedFilterFlags |= 0x100;
        unsupportedFilterFlags2 |= 8;
        unsupportedFilterFlags2 |= b10;
        unsupportedFilterFlags2 |= b20;
    }
}

static inline bool ReadVertexElement(const D3DVERTEXELEMENT9 *decl, unsigned int i, D3DVERTEXELEMENT9 &element)
{
    if (i >= MAX_FVF_DECL_SIZE)
    {
        return false;
    }
    element = decl[i];
    return element.Stream != 0xff || element.Type != D3DDECLTYPE_UNUSED;
}

static inline const float *VertexFloats(const unsigned char *base, unsigned short offset)
{
    return reinterpret_cast<const float *>(base + offset);
}

// FUNCTION: 0x0086B610
bool D3DDriver::D3DGraphicsDriver::LoadMeshFromXFile(const ECBase::ECString *filename, AttributeArray *positionValues,
                                                     AttributeArray *normalValues, AttributeArray *tangentValues,
                                                     AttributeArray *binormalValues,
                                                     GraphicsStructures::Array<AttributeArray> *textureSets,
                                                     ECBase::ECDynArray<unsigned> *indexValues)
{
    D3DVERTEXELEMENT9 decl[MAX_FVF_DECL_SIZE];
    D3DINDEXBUFFER_DESC indexDesc;
    unsigned long materialCount;
    ID3DXBuffer *adjacency;
    ID3DXBuffer *effects;
    ID3DXBuffer *materials;
    ID3DXMesh *mesh;
    void *data;

    D3DXLoadMeshFromXW(filename->c_str(), D3DXMESH_MANAGED, device, &adjacency, &materials, &effects, &materialCount,
                       &mesh);
    unsigned int vertexCount = mesh->GetNumVertices();
    unsigned int stride = mesh->GetNumBytesPerVertex();
    mesh->GetDeclaration(decl);
    mesh->LockVertexBuffer(D3DLOCK_READONLY, &data);
    if (vertexCount > 0)
    {
        unsigned int vertexOffset = 0;
        unsigned int remainingVertices = vertexCount;
        do
        {
            unsigned int textureSet = 0;
            unsigned int i = 0;
            const unsigned char *vertexData = static_cast<const unsigned char *>(data) + vertexOffset;
            D3DVERTEXELEMENT9 element;
            for (; ReadVertexElement(decl, i, element); ++i)
            {
                Math::Point4f value;
                // Float declarations supply one to four components, starting with x.
                switch (element.Type)
                {
                case D3DDECLTYPE_FLOAT4:
                    value.w = VertexFloats(vertexData, element.Offset)[3];
                case D3DDECLTYPE_FLOAT3:
                    value.z = VertexFloats(vertexData, element.Offset)[2];
                case D3DDECLTYPE_FLOAT2:
                    value.y = VertexFloats(vertexData, element.Offset)[1];
                case D3DDECLTYPE_FLOAT1:
                    value.x = VertexFloats(vertexData, element.Offset)[0];
                }
                switch (element.Usage)
                {
                case D3DDECLUSAGE_POSITION:
                    positionValues->PushBack(value);
                    break;
                case D3DDECLUSAGE_NORMAL:
                    normalValues->PushBack(value);
                    break;
                case D3DDECLUSAGE_TANGENT:
                    tangentValues->PushBack(value);
                    break;
                case D3DDECLUSAGE_BINORMAL:
                    binormalValues->PushBack(value);
                    break;
                case D3DDECLUSAGE_TEXCOORD: {
                    ++textureSet;
                    const unsigned int existingSets = textureSets->size;
                    if (existingSets < textureSet)
                    {
                        textureSets->PushBack(AttributeArray(0));
                    }
                    (*textureSets)[textureSet - 1].PushBack(value);
                    break;
                }
                default:
                    break;
                }
            }
            vertexOffset += stride;
        } while (--remainingVertices != 0);
    }
    mesh->UnlockVertexBuffer();
    unsigned int numFaces = mesh->GetNumFaces();
    IDirect3DIndexBuffer9 *indexBuffer;
    mesh->GetIndexBuffer(&indexBuffer);
    indexBuffer->GetDesc(&indexDesc);
    mesh->LockIndexBuffer(D3DLOCK_READONLY, &data);
    unsigned int indexCount = numFaces * 3;
    for (unsigned int k = 0; k < indexCount; ++k)
    {
        unsigned int index;
        if (indexDesc.Format == D3DFMT_INDEX16)
        {
            index = static_cast<const unsigned short *>(data)[k];
        }
        else if (indexDesc.Format == D3DFMT_INDEX32)
        {
            index = static_cast<const unsigned int *>(data)[k];
        }
        indexValues->push_back(index);
    }
    mesh->UnlockIndexBuffer();
    return true;
}

// FUNCTION: 0x0086BA80
D3DDriver::D3DGraphicsDriver::D3DGraphicsDriver(const CreationParameters *params, bool windowed,
                                                D3DDriver::D3DGraphicsDriverManager *mgr, HWND hwnd)
    : maxAnisotropy(1), windowed(windowed), manager(mgr), hwnd(hwnd), resetFailed(false), windowStyle(0), resetables(),
      resetablesMutex(true, 0), unsupportedFilterFlags(0), unsupportedFilterFlags2(0), stateCache()
{
    aspectCorrection = 1.0f;
    inScene = false;
    textureLoadWidth = -1;
    textureLoadHeight = -1;
    umbraRenderer = 0;
    resetables.Clear(false);
    parameterCopy = new CreationParameters;
    *parameterCopy = *params;
    device = 0;
    RECT rc;
    GetClientRect(hwnd, &rc);
    windowedRect = rc;
    RECT rc2;
    GetWindowRect(hwnd, &rc2);
    initialWindowRect = rc2;
    memset(&fullscreenRect, 0, sizeof(fullscreenRect));
    windowStyle = GetWindowLongW(hwnd, GWL_STYLE);
    RECT bounds;
    bounds.left = 0;
    bounds.top = 0;
    bounds.bottom = params->pp.BackBufferHeight;
    bounds.right = params->pp.BackBufferWidth;
    fullscreenRect = bounds;
    capsDriver = new D3DGraphicsCapabilitiesDriver(this);
    ClearStateValueTables();
    InitStateValueTables();
}

// FUNCTION: 0x0086BC90
void D3DDriver::D3DGraphicsDriver::RegisterResetable(D3DResetable *resetable)
{
    resetablesMutex.Lock(-1);
    resetables.push_back(resetable);
    resetablesMutex.Unlock();
}

// From src/Rendering/0x0086BCC0_D3DDriver_D3DDisplaySettings_SetFlags.cpp
// FUNCTION: 0x0086BCC0
void CD3DEnumeration::SetFlags(bool software, bool hardware, bool pureHardware, bool mixed)
{
    softwareVP = software;
    hardwareVP = hardware;
    pureHardwareVP = pureHardware;
    mixedVP = mixed;
}

// folded in the exe with Stub::GetDword_0x168 (0x0086B4D0)
int GraphicsStructures::ObjectNode::GetAssignedRoomId()
{
    return roomId;
}

// folded in the exe with SmartData::Attribute::Get (0x0053CC40)
int GraphicsStructures::ObjectNodeLight::Get()
{
    return affectDomain;
}
