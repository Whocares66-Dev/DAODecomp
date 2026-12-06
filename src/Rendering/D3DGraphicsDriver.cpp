// The original translation unit of the object 0x008681B0..0x0086CCA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /IC:/toolchains/dxsdk-nov2007/x/Include
#include "PCH/GraphicsPCH.h"
#include "dao_vc8_intrin.h"
#include <intrin.h>
#include <d3dx9.h>
#include "D3DDriver/D3DGraphicsDriver.h"
#include "CClientOptions.h"
#include "ECBase/ECString.h"
#include "GraphicsStructures/Array.h"
#include "Math/Point4f.h"
#include "D3DDriver/D3DBatch.h"
#include "D3DDriver/D3DBatchIndex.h"
#include "D3DDriver/D3DGraphicsCapabilitiesDriver.h"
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
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DVertexShader.h"
#include "D3DDriver/D3DViewport.h"
#include "ECBase/ECDynArray.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/VertexStreamMask.h"
#include "Renderer/VertexStreamList.h"
#include "Multithreading/Mutex.h"
#include "Multithreading/ScopedLock.h"
#include <d3d9.h>
#include <dao_x87.h>
#include <math.h>
#include <new>
#include <string.h>
#include <windows.h>
#include "Graphics/SwapChain.h"
#include <d3dx9tex.h>
#include "D3DDriver/D3DSaveSurfaceTask.h"
#include "Graphics/GraphicsDriver.h"
#include "Multithreading/ThreadManager.h"
#include "ECFileAccess/JPGFileAccess.h"
#include "ECFileAccess/PNGFileAccess.h"
#include "ECFileAccess/ImageTextInfo.h"
#include <map>
#include "D3DDriver/ScratchTextureKey.h"
#include <ctype.h>
#include <stdio.h>
#include "WideStringStream.h"
#include <stdlib.h>
#include <wchar.h>
#include <hash_map>
#include "ECBase/ECStringHashParams.h"
#include "GraphicsStructures/StreamDataXMLBuilder.h"
#include <stddef.h>
#include "IntLimits.h"
#include "Console/Console.h"
#include "EC/WorldTimer.h"
#include "ECMemory/Pools.h"
#include "Eclipse/UpdateAndRenderLoadingGUITask.h"
#include "EclipseGame.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "Graphics/GraphicsCapabilitiesDriver.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/MaterialManager.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialPass.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "GraphicsStructures/SceneCamera.h"
#include "GUI/ScaleformManager.h"
#include "IGameRenderOperation.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "Renderer/LightManagerDefault.h"
#include "Renderer/MoviePlayerInternal.h"
#include "Renderer/RenderCommandProcessorTask.h"
#include "Renderer/Renderer.h"
#include "Renderer/ScaleformRenderer.h"
#include "Renderer/ShaderParameter.h"
#include "Renderer/ShadowMaps.h"
#include "Renderer/SubmissionQueueNULL.h"
#include "GraphicsStructures/VertexElement.h"
#include "ResourceHandle.h"
#include "SmartData/Attribute.h"
#include "TexManager/TextureManager.h"
#include "Graphics/DisplaySettings.h"
#include "GFxMovieView.h"
#include "GuiMovieRef.h"
#include "Graphics/TextureInternal.h"
#include "GUI/GUISystem.h"
#include "GraphicsStructures/ObjectNodeAmbientLight.h"
#include "Angle.h"
#include <xmmintrin.h>
#include "Math/Matrix4x4f.h"
#include "Math/Vector3f.h"
#include "GraphicsStructures/ObjectNodeLight.h"
#include "CRoom.h"
#include "IRoomLayout.h"
#include "Math/VectorUA4f.h"
#include <vector>
#include <string>
#include "GraphicsStructures/ObjectNode.h"
#include "Physics/PhysicsObject.h"
#include "Quaternion.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/Morph.h"
#include "Math/SineFade.h"
#include "D3DDriver/D3DDisplaySettings.h"

extern CClientOptions *g_ClientOptions;

extern Eclipse::IGraphicsInternal *g_graphics;

namespace D3DDriver
{
unsigned int GetPrimitiveCount(unsigned int count, unsigned int primitiveType);

void ClearScratchTextureCache();

} // namespace D3DDriver

namespace GraphicsStructures
{
bool GetVertexElementMasks(void *elements, unsigned int *usage, unsigned int *texcoords, unsigned char *colors);

}

struct _D3DXIMAGE_INFO;

extern "C" HRESULT WINAPI D3DXCreateVolumeTextureFromFileInMemoryEx(IDirect3DDevice9 *dev, LPCVOID data, UINT dataSize,
                                                                    UINT w, UINT h, UINT d, UINT mips, DWORD usage,
                                                                    D3DFORMAT fmt, D3DPOOL pool, DWORD filter,
                                                                    DWORD mipFilter, D3DCOLOR colorKey,
                                                                    _D3DXIMAGE_INFO *srcInfo, PALETTEENTRY *palette,
                                                                    IDirect3DVolumeTexture9 **texture);

extern "C" HRESULT WINAPI D3DXCreateTextureFromFileInMemoryEx(IDirect3DDevice9 *dev, LPCVOID data, UINT dataSize,
                                                              UINT w, UINT h, UINT mips, DWORD usage, D3DFORMAT fmt,
                                                              D3DPOOL pool, DWORD filter, DWORD mipFilter,
                                                              D3DCOLOR colorKey, _D3DXIMAGE_INFO *srcInfo,
                                                              PALETTEENTRY *palette, IDirect3DTexture9 **texture);

static __forceinline unsigned int ToUsage(unsigned int flags)
{
    unsigned int usage = ((flags & 1) << 1 | flags & 4) << 6 | flags & 2;
    usage *= 4;
    usage |= flags >> 3 & 1;
    return usage;
}

static __forceinline int ConvertUsage(unsigned f, unsigned pool, unsigned &p)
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

// The base driver's destructor and LoadMeshFromXFile are inline in GraphicsDriver.h: the constructor's inlined base
// setup references its vftable, which emits them here.
// FUNCTION: 0x008680E0
unsigned int D3DDriver::GetPrimitiveCount(unsigned int count, unsigned int primitiveType)
{
    switch (primitiveType)
    {
    case 4:
        return count / 3;
    case 5:
    case 6:
        return count - 2;
    case 2:
        return count >> 1;
    case 3:
        return count - 1;
    case 1:
        return count;
    default:
        return 0;
    }
}

// FUNCTION: 0x00868140 Graphics::GraphicsDriver::~GraphicsDriver
// FUNCTION: 0x00868150 Graphics::GraphicsDriver::LoadMeshFromXFile
// FUNCTION: 0x00868180
inline Graphics::SwapChain::~SwapChain()
{
}

// From src/Rendering/0x00865230_D3DDriver_GetFormatColorBits.cpp

namespace D3DDriver
{
int GetFormatColorBits(int format);

}

template <> std::wistream &std::wistream::get(wchar_t &ch);

namespace Math
{
unsigned short *__cdecl FloatsToHalfFloats(unsigned short *, const float *, unsigned int);

}

typedef stdext::hash_map<ECBase::ECString, ECBase::ECString, ECBase::ECHashParams<ECBase::ECString> > StreamAttrMap;

namespace GraphicsStructures
{
int __cdecl ParseFloatList(const wchar_t *text, float *out, int stride);

int __cdecl ParseVertexElement(const wchar_t *text, int declType, unsigned char *out);

int __cdecl ParseIndexList(const wchar_t *text, int indexType, void *out);

} // namespace GraphicsStructures

namespace D3DDriver
{
unsigned int __cdecl GetVertexElementTypeSize(int type);

}

namespace ECBase
{
static __forceinline bool operator!=(ECString &a, const ECString &b)
{
    return a.operator!=(const_cast<ECString *>(&b));
}

} // namespace ECBase

static __forceinline bool StreamStringEqualWide(ECBase::ECString &a, const wchar_t *b)
{
    return a.operator==(b);
}

static __forceinline bool StreamStringNotEqualWide(ECBase::ECString &a, const wchar_t *b)
{
    return a.operator!=(b);
}

static __forceinline bool StreamAttrFound(StreamAttrMap &m, const ECBase::ECString &k)
{
    StreamAttrMap::iterator e = m.end();
    StreamAttrMap::iterator i = m.lower_bound(k);
    return i != e;
}

static __forceinline bool StreamAttrContains(StreamAttrMap &m, const ECBase::ECString &k)
{
    return !m.empty() && StreamAttrFound(m, k);
}

namespace GraphicsStructures
{
__forceinline const XMLBuilder &InitializeXMLBuilder(XMLBuilder *builder)
{
    builder->builderKind = 4;
    return *builder;
}

} // namespace GraphicsStructures

namespace ECMemory
{
void Free(void *p);

}

void __cdecl _invalid_parameter_noinfo();

bool IsLogSuppressed();

void __cdecl FUN_00542970(bool value); // 0x00542970, the setter for the graphics option at 0x00BF7B74

extern unsigned char g_gameRenderingEnabled;

extern ECBase::ECString g_emptyString;

extern unsigned int g_streamingThreadId;

extern Graphics::MaterialPass *g_lastAppliedMaterialPass;

extern const double g_aspectRatioSixteenByNine;

extern GUI::ScaleformManager *g_scaleformManager;

extern bool g_multiProcessorMode;

extern bool g_fullscreen;

namespace Multithreading
{
unsigned int GetCurrentThreadId();

}

namespace Renderer
{
void *__cdecl GetViewState();

void __cdecl SelectDepthPath();

void __cdecl BindMainRenderTarget(unsigned char flag);

void __cdecl SetRenderTarget(void *, unsigned int);

void ShutdownUmbra();

void ReleaseDriverManagerObject();

void SetLowEndHardwareMode(bool enabled);

void AutoDetectVideoSettings();

void InitUmbra(bool toolset);

Renderer *CreateRenderer(Graphics::GraphicsDriver *, void *, void *, int, int, int, int, int, int, int, bool);

Renderer *CreateOverlayRenderer(Renderer *);

} // namespace Renderer

namespace Graphics
{
void SetForceSimplePixelShader(bool value);

void __cdecl SelectRenderThreadDriver(bool threaded);

} // namespace Graphics

namespace GraphicsStructures
{
unsigned int __cdecl GetVertexStride(VertexElement *elements);

void AdvanceFrameStamp();

void ShutdownPrimitives();

void CreateParticleVertexPools();

void DestroyParticleVertexPools();

void InitializePrimitives(Graphics::GraphicsDriver *driver, int font, int segments);

void __cdecl ResetParticleVertexPools();

void *__cdecl CreateBoxPrimitive(const Math::Vector4f *corner, const Math::Vector4f *size, bool physics, int ownerId,
                                 bool flagA, bool flagB, float lifetime);

Graphics::IBaseObject *__cdecl CreateTriangleMeshPrimitive(int primitiveType, std::vector<float> *points,
                                                           ECBase::ECDynArray<unsigned int> *colours, bool physics);

} // namespace GraphicsStructures

namespace TexManager
{
void EnableAsyncLoading();

void EnableTexturePool();

} // namespace TexManager

static __forceinline Graphics::MaterialObjectInstance *CreateMaterial(Graphics::MaterialObjectManager *manager,
                                                                      const ECBase::ECString &name)
{
    return static_cast<Graphics::MaterialObjectInstance *>(
        manager->CreateInstance(const_cast<ECBase::ECString *>(&name)));
}

static __forceinline void SetClearFlags(Renderer::Renderer *renderer, const unsigned &flags)
{
    renderer->SetClearFlags(const_cast<unsigned *>(&flags));
}

static __forceinline Graphics::ICamera *SceneCameraOf(Graphics::ISceneInstance *scene)
{
    return static_cast<Graphics::ICamera *>(scene->GetCamera());
}

static __forceinline Graphics::ISceneInstance *OverlaySceneOf(Graphics::ICamera *camera)
{
    return camera->GetScene();
}

static __forceinline int ObjectCount(const ECBase::ECDynArray<Graphics::IBaseObject *> &objects)
{
    return static_cast<int>(objects.size());
}

static __forceinline Graphics::IBaseObject **ObjectBegin(ECBase::ECDynArray<Graphics::IBaseObject *> &objects)
{
    return ObjectCount(objects) ? &*objects.begin() : 0;
}

static __forceinline Graphics::IBaseObject **ObjectEnd(ECBase::ECDynArray<Graphics::IBaseObject *> &objects)
{
    return ObjectCount(objects) ? &*(objects.end() - 1) + 1 : 0;
}

static __forceinline double AbsSum2(float a, float b)
{
    return (float)fabs(a) + (float)fabs(b);
}

namespace Math
{
float __cdecl ReciprocalNR(float x);

}

__declspec(align(16)) extern const float g_zeroMatrix4x4[16];

// The original object 0x004D3360..0x004D4210 (tools/tu_map.py;
// dev/2026-11-24-tu-restore-2.md): Math::Matrix4x4f members with Gff4's two
// matrix byte-swappers, in the exe's order. Its STL COMDATs
// (basic_ostream::flush, sentry) come from the headers.

// Take the address of the header's inline copy assignment to emit its COMDAT.
typedef Math::Matrix4x4f &(Math::Matrix4x4f::*MatrixCopyAssignment)(const Math::Matrix4x4f &);

class OwnerSub
{
  public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1A();
    virtual void vf1B();
    virtual void vf1C();
    virtual void vf1D();
    virtual void vf1E();
    virtual void vf1F();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual unsigned char GetFlags();
};

namespace GraphicsStructures
{
class VSlots
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C(void *visitor);
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38(void *visitor);
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70(void *visitor);
};

class Visitor
{
  public:
    int pad0[9];
    unsigned flags; // +0x24
};

} // namespace GraphicsStructures

struct MorphTmp
{
    float x, y, z, w;
};

__forceinline void CopyMatrix(Math::Matrix4x4f *d, const Math::Matrix4x4f *s)
{
    _mm_store_ps(&d->m00, _mm_load_ps(&s->m00));
    _mm_store_ps(&d->m10, _mm_load_ps(&s->m10));
    _mm_store_ps(&d->m20, _mm_load_ps(&s->m20));
    _mm_store_ps(&d->m30, _mm_load_ps(&s->m30));
}

namespace Math
{
int __cdecl IsWithinTolerance(float a, float b, float tol);

float __cdecl SineEaseLookup(float t);

float __cdecl FastSqrt(float x);

} // namespace Math

static __forceinline float Rsqrt(float x)
{
    float r;
    _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&x)));
    r = r * ((3.0 - r * r * x) * 0.5);
    return r;
}

namespace Math
{
inline __declspec(noinline) float __cdecl FastSqrtNoRefine(float x);

}

static __forceinline float RsqrtEstimate(float x)
{
    float r;
    _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&x)));
    return r;
}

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
        r.width = parameterCopy->width;
        r.height = parameterCopy->height;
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
    *r = (float)clearRed;
    *g = (float)clearGreen;
    *b = (float)clearBlue;
    *a = (float)clearAlpha;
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
        nvp.Width = parameterCopy->width;
        nvp.Height = parameterCopy->height;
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
Graphics::VertexRenderStream *D3DDriver::D3DGraphicsDriver::CreateVertexStream(void *data, unsigned int size,
                                                                               unsigned int flags, int a4, bool a5,
                                                                               bool a6)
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
    return new D3DVertexStreamDriver(buffer, length, usage, data, a4, a5, a6, this);
}

// FUNCTION: 0x008688C0
void D3DDriver::D3DGraphicsDriver::DestroyStream(Graphics::RenderStream *stream_)
{
    D3DVertexStream *stream = (D3DVertexStream *)stream_;
    if (stream->GetStreamFlags() & 2)
        delete static_cast<D3DVertexStreamDriver *>(stream);
    else
        delete stream;
}

// FUNCTION: 0x008688E0
void D3DDriver::D3DGraphicsDriver::DrawBatch(Graphics::Batch *batch_, int p2, int p3, int p4, int p5)
{
    D3DBatch *batch = (D3DBatch *)batch_;
    if (batch->GetFlags() & 0x10)
    {
        if (batch->indexed)
        {
            DrawBatchIndexedRange((int)batch, batch->GetParam(), batch->GetResourceContext(), batch->GetVertexCount(),
                                  batch->GetStartIndex(), batch->GetPrimitiveCount(), p2, p3, p4, p5);
            return;
        }
        DrawBatchRange(batch, batch->GetParam(), batch->GetPrimitiveCount(), p2, p3, p4, p5);
        return;
    }
    batch->Draw(&stateCache, p2, p3, p4, p5);
}

// FUNCTION: 0x008689A0
void D3DDriver::D3DGraphicsDriver::DrawBatchRange(Graphics::Batch *batch, int p2, int p3, int p4, int p5, int p6,
                                                  int p7)
{
    static_cast<D3DBatch *>(batch)->DrawRange(&stateCache, p2, p3, p4, p5, p6, p7);
}

// FUNCTION: 0x008689E0
void D3DDriver::D3DGraphicsDriver::DrawBatchIndexedRange(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8,
                                                         int p9, int p10)
{
    D3DBatchIndex *batch = reinterpret_cast<D3DBatchIndex *>(p1);
    batch->DrawRange(&stateCache, p2, p3, p4, p5, p6, p7, p8, p9, reinterpret_cast<Graphics::IndexRenderStream *>(p10));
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
        return new D3DVertexShader(static_cast<const unsigned long *>(bytecode), device, this);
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
void D3DDriver::D3DGraphicsDriver::SetPixelShader(void *obj_)
{
    D3DPixelShader *obj = static_cast<D3DPixelShader *>(obj_);
    IDirect3DPixelShader9 *pixelShader = obj->GetD3DPixelShader();
    stateCache.SetPixelShader(pixelShader, false);
}

// FUNCTION: 0x00868D10
void D3DDriver::D3DGraphicsDriver::SetVertexShader(void *obj)
{
    D3DVertexShader *shader = static_cast<D3DVertexShader *>(obj);
    stateCache.SetVertexShader(shader->shader, false);
}

// FUNCTION: 0x00868D30
void D3DDriver::D3DGraphicsDriver::DestroyShader(void *shader_)
{
    Graphics::Shader *shader = static_cast<Graphics::Shader *>(shader_);
    if (shader->vf04() == 1)
        delete static_cast<D3DPixelShader *>(shader_);
    else
        delete shader;
}

// FUNCTION: 0x00868D50
void D3DDriver::D3DGraphicsDriver::SetVertexShaderConstantsFloat(int startRegister, void *data, int count)
{
    device->SetVertexShaderConstantF(startRegister, (const float *)data, count);
}

// FUNCTION: 0x00868D80
void D3DDriver::D3DGraphicsDriver::SetVertexShaderConstantsInt(int startRegister, void *data_, int count)
{
    const int *data = (const int *)data_;
    device->SetVertexShaderConstantI(startRegister, data, count);
}

// FUNCTION: 0x00868DB0
void D3DDriver::D3DGraphicsDriver::SetPixelShaderConstantsFloat(int startRegister, void *data, int count)
{
    device->SetPixelShaderConstantF(startRegister, (const float *)data, count);
}

// FUNCTION: 0x00868DE0
void D3DDriver::D3DGraphicsDriver::SetPixelShaderConstantsInt(int startRegister, void *data, int count)
{
    device->SetPixelShaderConstantI(startRegister, (const int *)data, count);
}

// FUNCTION: 0x00868E10
void D3DDriver::D3DGraphicsDriver::SetShaderConstants(int startRegister, void *data, int count, bool vertex,
                                                      bool isFloat)
{
    if (vertex)
    {
        if (isFloat)
        {
            device->SetVertexShaderConstantF(startRegister, (const float *)data, count);
            return;
        }
        device->SetVertexShaderConstantI(startRegister, (const int *)data, count);
        return;
    }
    if (isFloat)
    {
        device->SetPixelShaderConstantF(startRegister, (const float *)data, count);
        return;
    }
    device->SetPixelShaderConstantI(startRegister, (const int *)data, count);
}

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
    static const unsigned int s_renderStateToD3D[67] = {
        7,    8,    9,    0xE,  0xF,  0x13, 0x14, 0x16, 0x17, 0x18, 0x19, 0x1B, 0x1C, 0x22, 0x23, 0x24, 0x25,
        0x26, 0x30, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x88, 0x8C, 0x98, 0xA1, 0xA2, 0xA8, 0xAB,
        0xAE, 0xAF, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF, 0xC0, 0xC1, 0xC2, 0xC3, 0xCE, 0xCF, 0xD0, 0xD1,
        0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD};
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
    unsigned flags = ConvertUsage(inputUsage);
    flags &= 0xfffffdff;
    int d3dPool = s_poolToD3D[pool];
    inputUsage &= 8;
    if (inputUsage)
    {
        d3dPool = 0;
        pool = 0;
    }
    if (d3dPool == 0 && inputUsage == 0)
        flags |= 0x200;
    int d3dFormat = s_formatToD3D[formatIndex];
    device->CreateTexture(width, height, levels, flags, (D3DFORMAT)d3dFormat, (D3DPOOL)d3dPool,
                          (IDirect3DTexture9 **)&usage, 0);
    if (usage == 0)
    {
        return 0;
    }
    unsigned elementSize = s_formatElementSize[formatIndex];
    D3DTexture2D *result =
        new D3DTexture2D((IDirect3DTexture9 *)usage, width, height, levels, flags, d3dFormat, elementSize, pool, this);
    result->SetFormat(formatIndex);
    return result;
}

// FUNCTION: 0x008690F0
Graphics::TextureVolume *D3DDriver::D3DGraphicsDriver::CreateVolumeTextureFromMemory(
    unsigned int width, unsigned int height, unsigned int depth, unsigned int mips, unsigned int flags, int formatIndex,
    const void *data, unsigned int dataSize)
{
    IDirect3DVolumeTexture9 *tex;
    unsigned upper = ((flags & 1) ? D3DUSAGE_DYNAMIC : 0) | ((flags & 4) ? D3DUSAGE_AUTOGENMIPMAP : 0);
    upper |= ((flags & 2) ? D3DUSAGE_WRITEONLY : 0);
    D3DFORMAT d3dFmt = s_formatToD3D[formatIndex];
    unsigned target = ((flags & 8) ? D3DUSAGE_RENDERTARGET : 0);
    unsigned usage = target | upper;
    D3DXCreateVolumeTextureFromFileInMemoryEx(device, data, dataSize, width, height, depth, mips, flags, d3dFmt,
                                              D3DPOOL_MANAGED, 0xffffffff, 0xffffffff, usage, 0, 0, &tex);
    unsigned elemSize = s_formatElementSize[formatIndex];
    int fmt = formatIndex;
    D3DTextureVolume *obj = new D3DTextureVolume(tex, width, height, depth, mips, d3dFmt, elemSize, this);
    obj->SetFormat(fmt);
    return obj;
}

// FUNCTION: 0x00869200
Graphics::Texture2D *D3DDriver::D3DGraphicsDriver::CreateTextureFromMemory(const void *data, unsigned int size)
{
    int w = textureLoadWidth < 0 ? -2 : textureLoadWidth;
    int h = textureLoadHeight < 0 ? -2 : textureLoadHeight;

    textureLoadWidth = -1;
    textureLoadHeight = -1;
    IDirect3DTexture9 *tex = 0;
    if (D3DXCreateTextureFromFileInMemoryEx(device, data, size, w, h, 1, 0, D3DFMT_UNKNOWN, D3DPOOL_MANAGED, -1, -1, 0,
                                            0, 0, &tex) < 0)
        return 0;
    IDirect3DSurface9 *surf;
    tex->GetSurfaceLevel(0, &surf);
    D3DSURFACE_DESC desc;
    surf->GetDesc(&desc);
    int value;
    switch (desc.Format)
    {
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
    D3DTexture2D *obj = new D3DTexture2D(tex, desc.Width, desc.Height, 0, 0, desc.Format, 4, 1, this);
    obj->SetFormat(value);
    return obj;
}

// FUNCTION: 0x008693C0
Graphics::TextureCubeMap *D3DDriver::D3DGraphicsDriver::CreateTextureCubeMap(unsigned int edge, unsigned int levels,
                                                                             unsigned int flags, unsigned int fmt,
                                                                             unsigned int pool)
{
    unsigned f = flags;
    unsigned p;
    unsigned usage = ConvertUsage(f, pool, p);
    unsigned format = s_formatToD3D[fmt];
    if (f & 8)
        p = 0;
    IDirect3DCubeTexture9 *tex;
    device->CreateCubeTexture(edge, levels, usage, (D3DFORMAT)format, (D3DPOOL)p, &tex, 0);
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
    D3DFORMAT d3dFmt = s_formatToD3D[format];
    unsigned int a = ((usage & 1) ? D3DUSAGE_DYNAMIC : 0) | ((usage & 4) ? D3DUSAGE_AUTOGENMIPMAP : 0);
    a |= (usage & 2) ? D3DUSAGE_WRITEONLY : 0;
    unsigned int b = (usage & 8) ? D3DUSAGE_RENDERTARGET : 0;
    unsigned int bits = b | a;
    device->CreateVolumeTexture(width, height, depth, levels, bits, d3dFmt, D3DPOOL_MANAGED, &d3dTex, 0);
    usage = s_formatElementSize[format];
    D3DTextureVolume *obj = new D3DTextureVolume(d3dTex, width, height, depth, levels, d3dFmt, usage, this);
    obj->SetFormat(format);
    return obj;
}

// FUNCTION: 0x008695D0
void D3DDriver::D3DGraphicsDriver::DestroyTexture(void *texture_)
{
    Graphics::TextureInternal *texture = static_cast<Graphics::TextureInternal *>(texture_);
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
    if (hr == (int)0x88760866)
        depth = 0;
    return (Graphics::RenderTarget *)new D3DRenderTarget(backBuffer, depth, 1, this, 1, index);
}

// FUNCTION: 0x008696E0
Graphics::RenderTarget *D3DDriver::D3DGraphicsDriver::CreateTextureRenderTarget(void *texture, int depthMode,
                                                                                int formatIndex)
{
    D3DTexture2D *tex = static_cast<D3DTexture2D *>(texture);
    if (!tex)
        return 0;
    if (tex->GetKind() != 1)
        return 0;
    D3DTextureMixIn &backing = (D3DTextureMixIn &)*tex;
    IDirect3DTexture9 *native = static_cast<IDirect3DTexture9 *>(backing.GetBaseTexture());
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
void D3DDriver::D3DGraphicsDriver::StretchRect(void *src, void *dst, const tagRECT *srcRect, const tagRECT *dstRect,
                                               int filter)
{
    device->StretchRect(((D3DRenderTarget *)src)->GetColorSurface(), srcRect,
                        ((D3DRenderTarget *)dst)->GetColorSurface(), dstRect,
                        (D3DTEXTUREFILTERTYPE)samplerStateValueTable[filter]);
}

// FUNCTION: 0x00869890
void D3DDriver::D3DGraphicsDriver::SetTexture(void *texture, int stage)
{
    if (texture != 0)
    {
        static_cast<Graphics::TextureInternal *>(texture)->BindToStage(stage);
        return;
    }
    stateCache.SetTexture(stage, 0, false);
}

// FUNCTION: 0x008698C0
void D3DDriver::D3DGraphicsDriver::UpdateTexture(void *src_, void *dst_)
{
    __assume(src_ != 0 && dst_ != 0);
    D3DTextureMixIn *src = (D3DTextureMixIn *)static_cast<D3DTexture2D *>(src_);
    D3DTextureMixIn *dst = (D3DTextureMixIn *)static_cast<D3DTexture2D *>(dst_);
    device->UpdateTexture(src->GetBaseTexture(), dst->GetBaseTexture());
}

// FUNCTION: 0x00869900
void D3DDriver::D3DGraphicsDriver::CopyBackBufferToSurface(void *target, int index)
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

const unsigned int D3DDriver::D3DGraphicsDriver::s_primitiveTypeToD3D[6] = {4, 5, 6, 2, 3, 1};

const unsigned int D3DDriver::D3DGraphicsDriver::s_poolToD3D[4] = {0, 1, 2, 3};

const int D3DDriver::D3DGraphicsDriver::s_samplerStateToD3D[12] = {1, 2, 3, 5, 6, 7, 8, 9, 10, 11, 12, 4};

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
    (D3DFORMAT)MAKEFOURCC('A', 'T', 'I', '2'),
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

unsigned int GetVertexElementTypeSize(int type);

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
bool D3DDriver::D3DGraphicsDriver::HasDisplaySettingsChanged(const D3DDisplaySettings *settings)
{
    const D3DDisplaySettings *p = parameterCopy;
    if (settings->adapterOrdinal == p->adapterOrdinal && settings->deviceType == p->deviceType &&
        settings->behaviorFlags == p->behaviorFlags)
        return false;
    return true;
}

// FUNCTION: 0x00869A90
bool D3DDriver::D3DGraphicsDriver::ToggleFullscreen()
{
    windowed = (windowed == false);
    CreationParameters settings = *(CreationParameters *)parameterCopy;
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
    return manager->FindBestCreationParameters(&settings, (int *)&settings, mode, hwnd, this, true);
}

// FUNCTION: 0x00869B90
bool D3DDriver::D3DGraphicsDriver::SetDisplaySettings(const D3DDisplaySettings *settings)
{
    ::operator delete(parameterCopy);
    D3DDisplaySettings *p = (D3DDisplaySettings *)::operator new(0x48);
    parameterCopy = p;
    *p = *settings;
    return true;
}

// FUNCTION: 0x00869BD0
void D3DDriver::D3DGraphicsDriver::ApplyWindowStyle()
{
    if (windowed)
    {
        SetWindowLongW(hwnd, -0x10, windowStyle);
    }
    else
    {
        SetWindowLongW(hwnd, -0x10, 0x90080000);
    }
    bool ok = g_graphics->IsGameRenderingEnabled();
    if (ok)
    {
        ShowWindow(hwnd, 5);
    }
}

// FUNCTION: 0x00869C30
void D3DDriver::D3DGraphicsDriver::SetGammaRamp(const int *red, const int *green, const int *blue)
{
    if (device != 0)
    {
        D3DGAMMARAMP ramp;
        memcpy(ramp.red, red, 512);
        memcpy(ramp.green, green, 512);
        memcpy(ramp.blue, blue, 512);
        device->SetGammaRamp(0, 0, &ramp);
    }
}

// FUNCTION: 0x00869CC0
void *D3DDriver::D3DGraphicsDriver::GetUmbraRenderer()
{
    if (umbraRenderer == 0)
    {
        umbraRenderer = new D3DUmbraRenderer(device, this);
    }
    return umbraRenderer;
}

// FUNCTION: 0x00869D40
void D3DDriver::D3DGraphicsDriver::DestroyUmbraRenderer(void *renderer)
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

// From src/Rendering/0x0086E020_D3DDriver_NvapiStatusIsError.cpp
// Candidate for 0x0086E020 D3DDriver::NvapiStatusIsError.

int FUN_00A1E7A4(int status, char *buf);

namespace D3DDriver
{
bool NvapiStatusIsError(int status);

unsigned int VertexElementSizeOf(int type);

} // namespace D3DDriver

// FUNCTION: 0x00869F20
unsigned int D3DDriver::VertexElementSizeOf(int type)
{
    return GetVertexElementTypeSize(type);
}

extern const unsigned int DAT_00AF0448;

extern const unsigned int DAT_00AF0458;

namespace D3DDriver
{
int NextPowerOfTwo(int n);

unsigned ToD3DXImageFileFormat(unsigned format);

} // namespace D3DDriver

// FUNCTION: 0x00869F30
Graphics::SwapChain *D3DDriver::D3DGraphicsDriver::CreateSwapChain(HWND__ *hwnd, int p2, int p3, bool p4, int p5,
                                                                   bool p6)
{
    D3DSURFACE_DESC desc;
    D3DPRESENT_PARAMETERS pp;
    IDirect3DSwapChain9 *swap;
    memset(&pp, 0, 0x38);
    IDirect3DDevice9 *dev = device;
    int width = p2;
    int height = p3;
    IDirect3DSurface9 *backBuffer;
    IDirect3DSurface9 *depth;
    pp.BackBufferWidth = width;
    pp.BackBufferHeight = height;
    dev->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &backBuffer);
    backBuffer->GetDesc((D3DSURFACE_DESC *)&desc);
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
    if ((char)(int)p4 != 0)
    {
        pp.EnableAutoDepthStencil = 1;
        pp.AutoDepthStencilFormat = D3DFMT_D24S8;
        device->CreateDepthStencilSurface(width, height, D3DFMT_D24S8, (D3DMULTISAMPLE_TYPE)desc.MultiSampleType,
                                          desc.MultiSampleQuality, TRUE, &depth, 0);
    }
    device->CreateAdditionalSwapChain((D3DPRESENT_PARAMETERS *)&pp, &swap);
    return (Graphics::SwapChain *)new D3DDriver::D3DSwapChain(swap, this, hwnd, depth, p6);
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
        return (Graphics::SwapChain *)new D3DSwapChain(sc, this, 0, ds, p);
    }
    return 0;
}

// FUNCTION: 0x0086A210
int GraphicsStructures::StreamDataXMLBuilder::GetUsage()
{
    return usage;
}

// folded in the exe with Stub::GetDword_0x5C (0x00874E40)
int GraphicsStructures::StreamDataXMLBuilder::GetVertexCount()
{
    return vertexCount;
}

// From
// src/Rendering/0x0086A220_D3DDriver_D3DIndexStreamDriver_D3DIndexStreamDriver.cpp
// FUNCTION: 0x0086A220
D3DDriver::D3DIndexStreamDriver::D3DIndexStreamDriver(IDirect3DIndexBuffer9 *buffer, unsigned int size,
                                                      unsigned int usageFlags, unsigned int fmt, const void *initial,
                                                      D3DGraphicsDriver *driver)
    : D3DIndexStream(size, fmt), D3DResetable(driver)
{
    locked = false;
    indexBuffer = buffer;
    usage = usageFlags;
    void *dst = ::operator new(size);
    shadowCopy = dst;
    if (initial != 0)
    {
        memcpy(dst, initial, size);
        t.flag = false;
    }
    else
    {
        memset(dst, 0, size);
    }
    unk4 = 10;
    shadow40 = 0;
    shadow44 = 0;
    shadow48 = 0;
}

// From
// src/Rendering/0x0086A330_D3DDriver_D3DIndexStreamDriver_D3DIndexStreamDriver.cpp
// FUNCTION: 0x0086A330
D3DDriver::D3DIndexStreamDriver::~D3DIndexStreamDriver()
{
    IDirect3DIndexBuffer9 *buffer = indexBuffer;
    buffer->Release();
    operator delete(shadowCopy);
}

// folded in the exe with Stub::GetDword_0x3C (0x004F6A90)
void *D3DDriver::D3DIndexStreamDriver::GetShadowCopy()
{
    return shadowCopy;
}

// folded in the exe with Stub::GetDword_0x34 (0x00A53690)
IDirect3DIndexBuffer9 *D3DDriver::D3DIndexStreamDriver::GetD3DIndexBuffer()
{
    return indexBuffer;
}

// folded in the exe with D3DResetable::OnDeviceLost (0x0086FF60)
void D3DDriver::D3DIndexStreamDriver::OnDeviceLost(int)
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
    static const unsigned int s_indexFormatToD3D[2] = {0x65, 0x66};
    D3DFORMAT fmt = (D3DFORMAT)s_indexFormatToD3D[fmtIndex];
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
    float local_e4 = 1.0f;
    bool bVar6;
    if (g_ClientOptions == 0 || g_ClientOptions->disableAspectRatioCorrection.Get() == 0)
    {
        bVar6 = false;
    }
    else
    {
        bVar6 = true;
    }
    const D3DDisplaySettings *settings = parameterCopy;
    if (settings != 0 && settings->windowed == 0 && !bVar6)
    {
        DEVMODEW local_e0;
        local_e0.dmSize = 0xdc;
        local_e0.dmDriverExtra = 0;
        BOOL BVar8 = EnumDisplaySettingsW(NULL, (DWORD)-2, &local_e0);
        if (BVar8 != 0 && (local_e0.dmFields & 0x80000) != 0 && (local_e0.dmFields & 0x100000) != 0)
        {
            unsigned w = parameterCopy->width;
            unsigned h = parameterCopy->height;
            if ((local_e0.dmFields & 0x80) != 0)
            {
                if (local_e0.dmOrientation == 0 || local_e0.dmOrientation == 2)
                    local_e4 = ((float)local_e0.dmPelsWidth / (float)w) / ((float)local_e0.dmPelsHeight / (float)h);
                else
                    local_e4 = ((float)local_e0.dmPelsHeight / (float)h) / ((float)local_e0.dmPelsWidth / (float)w);
            }
            else
            {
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

// FUNCTION: 0x0086A710
Graphics::Batch *D3DDriver::D3DGraphicsDriver::CreateBatch(void *streamList, unsigned int vertexCount,
                                                           unsigned int primitiveType, unsigned int firstVertex,
                                                           void *elements, int)
{
    typedef ECBase::ECDynArray<Renderer::VertexStreamEntry> Streams;
    Streams &streams = *static_cast<Streams *>(streamList);
    D3DBatch *batch = 0;
    Graphics::VertexStreamMask mask;
    unsigned usage, texcoords;
    unsigned char colors;
    int *declarationElements = static_cast<int *>(elements);
    GraphicsStructures::GetVertexElementMasks(declarationElements, &usage, &texcoords, &colors);
    mask.SetUsage(usage);
    mask.SetTexCoords(texcoords);
    mask.SetColors(colors);
    unsigned type = s_primitiveTypeToD3D[primitiveType];
    unsigned primitiveCount = GetPrimitiveCount(vertexCount, type);
    D3DVertexDeclaration *declaration = new D3DVertexDeclaration(declarationElements, device, this);
    batch = new D3DBatch(4, primitiveCount, type, firstVertex, declaration, false);
    memcpy(&batch->vertexStreamMask, &mask, sizeof(mask));
    unsigned streamCount = streams.InlineSize();
    for (unsigned i = 0; i < streamCount; ++i)
    {
        batch->AddVertexStream(streams[i].stream, streams[i].offset, streams[i].byteOffset, streams[i].stride, false);
    }
    return batch;
}

// FUNCTION: 0x0086A950
Graphics::Batch *D3DDriver::D3DGraphicsDriver::CreateBatchWithPrimitive(void *streamList, int count, int primitive, int,
                                                                        int firstVertex, void *elements, int)
{
    typedef ECBase::ECDynArray<Renderer::VertexStreamEntry> Streams;
    Streams &streams = *static_cast<Streams *>(streamList);
    Graphics::VertexStreamMask mask;
    unsigned usage, texcoords;
    unsigned char colors;
    int *declarationElements = static_cast<int *>(elements);
    GraphicsStructures::GetVertexElementMasks(declarationElements, &usage, &texcoords, &colors);
    mask.SetUsage(usage);
    mask.SetTexCoords(texcoords);
    mask.SetColors(colors);
    unsigned type = s_primitiveTypeToD3D[primitive];
    unsigned primitiveCount = GetPrimitiveCount(count, type);
    D3DVertexDeclaration *declaration = new D3DVertexDeclaration(declarationElements, device, this);
    D3DBatch *batch = new D3DBatch(0x16, primitiveCount, type, firstVertex, declaration, false);
    memcpy(&batch->vertexStreamMask, &mask, sizeof(mask));
    unsigned streamCount = streams.InlineSize();
    for (unsigned i = 0; i < streamCount; ++i)
    {
        batch->AddVertexStream(streams[i].stream, streams[i].offset, streams[i].byteOffset, streams[i].stride, false);
    }
    return batch;
}

// FUNCTION: 0x0086AB90
Graphics::Batch *D3DDriver::D3DGraphicsDriver::CreateIndexedBatch(void *indexBuffer, void *streamList,
                                                                  unsigned int indexCount, unsigned int primitiveType,
                                                                  int firstVertex, int startIndex, int minVertexIndex,
                                                                  void *elements, int vertexCount, int,
                                                                  bool alternateType)
{
    typedef ECBase::ECDynArray<Renderer::VertexStreamEntry> Streams;
    Streams &streams = *static_cast<Streams *>(streamList);
    D3DBatchIndex *batch = 0;
    Graphics::VertexStreamMask mask;
    unsigned usage, texcoords;
    unsigned char colors;
    int *declarationElements = static_cast<int *>(elements);
    GraphicsStructures::GetVertexElementMasks(declarationElements, &usage, &texcoords, &colors);
    mask.SetUsage(usage);
    mask.SetTexCoords(texcoords);
    mask.SetColors(colors);
    unsigned type = s_primitiveTypeToD3D[primitiveType];
    unsigned primitiveCount = GetPrimitiveCount(indexCount, type);
    D3DVertexDeclaration *declaration = new D3DVertexDeclaration(declarationElements, device, this);
    int typeTag = alternateType ? 0x17 : 2;
    batch = new D3DBatchIndex(typeTag, primitiveCount, type, firstVertex, vertexCount, startIndex, minVertexIndex,
                              declaration);
    memcpy(&batch->vertexStreamMask, &mask, sizeof(mask));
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
    CreationParameters copy = *reinterpret_cast<CreationParameters *>(parameterCopy);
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
    bool result = manager->FindBestCreationParameters(&copy, reinterpret_cast<int *>(&copy), t, hwnd, this, true);
    *width = copy.pp.BackBufferWidth;
    *height = copy.pp.BackBufferHeight;
    HWND desk = GetDesktopWindow();
    RECT rc;
    GetClientRect(desk, &rc);
    SetWindowPos(hwnd, (HWND)-2, (rc.right - *width - rc.left) / 2, (rc.bottom - *height - rc.top) / 2, 0, 0, 1);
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
        resetables[i]->OnDeviceLost(reinterpret_cast<int>(device));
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
        r->ReleaseForReset(reinterpret_cast<int>(device));
    }
    if (umbraRenderer != 0)
        umbraRenderer->ReleaseResources((int)device);
    int hr = dev->TestCooperativeLevel();
    while (hr != (int)0x88760869 && hr != 0)
    {
        Sleep(100);
        hr = dev->TestCooperativeLevel();
    }
    CreationParameters *params = reinterpret_cast<CreationParameters *>(parameterCopy);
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
        umbraRenderer->RecreateQueries((int)device);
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

// From
// src/Rendering/0x0086B330_D3DDriver_D3DGraphicsDriver_UnregisterResetable.cpp
// FUNCTION: 0x0086B330
void D3DDriver::D3DGraphicsDriver::UnregisterResetable(D3DResetable *resetable)
{
    resetablesMutex.Lock(-1);
    resetables.RemoveValue(resetable);
    resetablesMutex.Unlock();
}

namespace
{
typedef D3DDriver::D3DStateCache StdLayoutClass0;

typedef char StdOffset0_unk0[offsetof(StdLayoutClass0, device) == 0x0 ? 1 : -1];

typedef char StdOffset0_first[offsetof(StdLayoutClass0, first) == 0x4 ? 1 : -1];

typedef char StdOffset0_second[offsetof(StdLayoutClass0, second) == 0x30DC ? 1 : -1];

typedef char StdOffset0_stateChanges[offsetof(StdLayoutClass0, stateChanges) == 0x61B4 ? 1 : -1];

typedef char StdOffset0_stamps[offsetof(StdLayoutClass0, stamps) == 0x61C4 ? 1 : -1];

typedef char StdOffset0_counter719c[offsetof(StdLayoutClass0, counter719c) == 0x719C ? 1 : -1];

typedef char StdOffset0_pad_71A0[offsetof(StdLayoutClass0, pad_71A0) == 0x71A0 ? 1 : -1];

typedef char StdOffset0_textureStageCount[offsetof(StdLayoutClass0, textureStageCount) == 0x71A4 ? 1 : -1];

typedef char StdOffset0_samplerCount[offsetof(StdLayoutClass0, samplerCount) == 0x71A8 ? 1 : -1];

typedef char StdOffset0_streamCount[offsetof(StdLayoutClass0, streamCount) == 0x71AC ? 1 : -1];

} // namespace

// From src/Rendering/0x0086B360_D3DDriver_D3DStateCache_D3DStateCache.cpp
// FUNCTION: 0x0086B360
inline D3DDriver::D3DStateCache::~D3DStateCache()
{
}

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
        resetables[i]->OnDeviceLost((int)device);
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
inline void D3DDriver::D3DGraphicsDriver::SetResetFailed(bool param_1)
{
    resetFailed = param_1;
}

// FUNCTION: 0x0086B4C0 D3DDriver::D3DGraphicsDriver::GetResetFailed

// folded in the exe with Stub::GetDword_0x168 (0x0086B4D0)
// FUNCTION: 0x0086B4D0
inline HWND__ *D3DDriver::D3DGraphicsDriver::GetWindowHandle()
{
    return hwnd;
}

// Folded with D3DDriver::D3DGraphicsDriver::GetResetFailed (0x0086B4C0).
bool Eclipse::IGraphicsInternal::GetByte_0x16C()
{
    return loadingScreenOn;
}

template <class T> __forceinline T *RangeEnd(ECBase::ECDynArray<T> &v)
{
    return v.size() != 0 ? &*(v.end() - 1) + 1 : 0;
}

// Folded with D3DDriver::D3DGraphicsDriver::GetWindowHandle (0x0086B4D0).
int GraphicsStructures::ObjectNode::GetAssignedRoomId()
{
    return roomId;
}

// folded in the exe with SmartData::Attribute::Get (0x0053CC40)
int GraphicsStructures::ObjectNodeLight::Get()
{
    return affectDomain;
}

// FUNCTION: 0x0086B4E0
inline void D3DDriver::D3DGraphicsDriver::SetTextureLoadSize(int width, int height)
{
    textureLoadWidth = width;
    textureLoadHeight = height;
}

// FUNCTION: 0x0086B500
inline void *D3DDriver::D3DGraphicsDriver::GetDevice()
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

typedef GraphicsStructures::Array<Math::Point4f> AttributeArray;

static inline bool ReadVertexElement(const D3DVERTEXELEMENT9 *decl, unsigned int i, D3DVERTEXELEMENT9 &element)
{
    if (i >= MAX_FVF_DECL_SIZE)
    {
        return false;
    }
    element = decl[i];
    return element.Stream != 0xff || element.Type != D3DDECLTYPE_UNUSED;
}

static __forceinline const float *VertexFloats(const unsigned char *base, unsigned short offset)
{
    return reinterpret_cast<const float *>(base + offset);
}

// FUNCTION: 0x0086B610
bool D3DDriver::D3DGraphicsDriver::LoadMeshFromXFile(int filename, int positions, int normals, int tangents,
                                                     int binormals, int textures, int indices)
{
    const ECBase::ECString &file = *reinterpret_cast<const ECBase::ECString *>(filename);
    AttributeArray *positionValues = reinterpret_cast<AttributeArray *>(positions);
    AttributeArray *normalValues = reinterpret_cast<AttributeArray *>(normals);
    AttributeArray *tangentValues = reinterpret_cast<AttributeArray *>(tangents);
    AttributeArray *binormalValues = reinterpret_cast<AttributeArray *>(binormals);
    GraphicsStructures::Array<AttributeArray> *textureSets =
        reinterpret_cast<GraphicsStructures::Array<AttributeArray> *>(textures);
    ECBase::ECDynArray<unsigned> *indexValues = reinterpret_cast<ECBase::ECDynArray<unsigned> *>(indices);
    D3DVERTEXELEMENT9 decl[MAX_FVF_DECL_SIZE];
    D3DINDEXBUFFER_DESC indexDesc;
    struct
    {
        unsigned long materialCount;
        ID3DXBuffer *adjacency;
        ID3DXBuffer *effects;
        ID3DXBuffer *materials;
    } meshInfo;
    ID3DXMesh *mesh;
    void *data;

    D3DXLoadMeshFromXW(file.c_str(), D3DXMESH_MANAGED, device, &meshInfo.adjacency, &meshInfo.materials,
                       &meshInfo.effects, &meshInfo.materialCount, &mesh);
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
D3DDriver::D3DGraphicsDriver::D3DGraphicsDriver(unsigned int *params, bool windowed,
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
    parameterCopy = (D3DDisplaySettings *)::operator new(0x48);
    memcpy(parameterCopy, params, 0x48);
    device = 0;
    RECT rc;
    GetClientRect(hwnd, &rc);
    windowedRect = rc;
    RECT rc2;
    GetWindowRect(hwnd, &rc2);
    initialWindowRect = rc2;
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

// FUNCTION: 0x0086BC90
void D3DDriver::D3DGraphicsDriver::RegisterResetable(D3DResetable *resetable)
{
    resetablesMutex.Lock(-1);
    resetables.push_back(resetable);
    resetablesMutex.Unlock();
}

// From src/Rendering/0x0086BCC0_D3DDriver_D3DDisplaySettings_SetFlags.cpp
// FUNCTION: 0x0086BCC0
void D3DDriver::D3DDisplaySettings::SetFlags(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    flag39 = r;
    flag3A = g;
    flag3B = b;
    flag3C = a;
}
