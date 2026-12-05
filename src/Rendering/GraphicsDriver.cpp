// Consolidated Graphics::GraphicsDriver translation unit, functions in exe order (0x0041D430..0x008681B0).

#define GRAPHICS_DRIVER_OUT_OF_LINE_DESTRUCTOR
// MSVC 8's intrinsic declarations conflict with the Windows SDK prototypes.
#define _interlockedbittestandset msvc8_interlockedbittestandset
#define _interlockedbittestandreset msvc8_interlockedbittestandreset
#include "Graphics/GraphicsDriver.h"
#undef GRAPHICS_DRIVER_OUT_OF_LINE_DESTRUCTOR
#include "Graphics/SwapChain.h"
#include "Graphics/RenderTarget.h"
#include "Graphics/Texture2D.h"
#include "Graphics/LockedRect.h"
#include "D3DDriver/D3DPixelShader.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DViewport.h"
#include "ECBase/ECString.h"
#include "Eclipse/IGraphicsInternal.h"
#include "GraphicsStructures/FontGlyphBatch.h"
#include <math.h>
#include <string.h>

extern Eclipse::IGraphicsInternal *g_graphics;

#include <intrin.h>
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialManager.h"
#include "CClientExoApp.h"
#include "Math/Vector4f.h"
#include <xmmintrin.h>
#include "Math/Matrix4x4f.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/Batch.h"
#include "Graphics/MaterialObjectInstance.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Renderer/EclipseUmbraScene.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "GraphicsStructures/ObjectNodeCloth.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialPass.h"
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialArtTexture.h"
#include "ECBase/ECDynArray.h"
#include "Graphics/IRenderable.h"
#include "Umbra/ReferenceCount.h"
#undef _interlockedbittestandreset
#undef _interlockedbittestandset

namespace Renderer
{
namespace ShadowMaps
{
void __cdecl SetEnabled(unsigned char enabled);

void SetDetailLevel(int level);

} // namespace ShadowMaps

void *__cdecl GetViewState();

} // namespace Renderer

extern bool g_lowEndHardwareMode;

extern int g_graphicsDetailLevel;

extern float g_emitterLodDistance0[3];

extern float g_treeLodFactor;

extern float g_creatureShowDistance;

bool __cdecl MaskedFlagsDiffer(unsigned int mask, unsigned int a, unsigned int b);

// FUNCTION: 0x0041D430
void Graphics::GraphicsDriver::GetClearColor(float *r, float *g, float *b, float *a)
{
}

// FUNCTION: 0x0053A7A0
void Graphics::GraphicsDriver::BindSwapSurface(void *surface)
{
    ((SwapChain *)surface)->BindSwapSurface();
}

// FUNCTION: 0x0053A7B0
void Graphics::GraphicsDriver::PresentSurface(void *surface)
{
    bool presented = ((SwapChain *)surface)->Present();
    g_graphics->SetFlag_0xCB(presented);
}

// FUNCTION: 0x0053A7E0
void Graphics::GraphicsDriver::PresentSurfaceRect(void *surface, int a, int b, int c, int d, int e)
{
    bool presented = ((SwapChain *)surface)->PresentSurfaceRect(a, b, c, d, (HWND)e);
    g_graphics->SetFlag_0xCB(presented);
}

// FUNCTION: 0x0053A820
void Graphics::GraphicsDriver::ApplyViewport(void *object)
{
    static_cast<D3DDriver::D3DViewport *>(object)->Apply();
}

// FUNCTION: 0x0053A830
int Graphics::GraphicsDriver::vfunction69(
    void *object, const std::basic_string<char, std::char_traits<char>, ECMemory::StringAllocator<char> > &name)
{
    // The executable identifies the operation by slot 10. The object's interface
    // is still unnamed.
    typedef int(__thiscall * ObjectOperation)(
        void *, const std::basic_string<char, std::char_traits<char>, ECMemory::StringAllocator<char> > &);
    ObjectOperation *operations = *static_cast<ObjectOperation **>(object);
    return operations[10](object, name);
}

// FUNCTION: 0x0053A850
void Graphics::GraphicsDriver::SetTexture(void *texture, int stage)
{
    static_cast<TextureInternal *>(texture)->BindToStage(stage);
}

// Slot 72; slot 70 (vfunction70, a shader's slot 2) compiles to the same body.
// FUNCTION: 0x0053A870
void Graphics::GraphicsDriver::vfunction72(void *texture, int sampler)
{
    static_cast<TextureInternal *>(texture)->BindToStageIfValid(sampler);
}

// The pixel and vertex shader interfaces use the same slots for these setters.
// FUNCTION: 0x0053A890
void Graphics::GraphicsDriver::SetShaderParameterScalar(void *param, int index, void *data)
{
    static_cast<PixelShader *>(param)->SetParameterScalar(index, reinterpret_cast<int>(data));
}

// FUNCTION: 0x0053A8B0
void Graphics::GraphicsDriver::SetShaderParameterFloat4(void *param, int index, float *data)
{
    static_cast<PixelShader *>(param)->SetParameterVector2(index, data);
}

// FUNCTION: 0x0053A8D0
void Graphics::GraphicsDriver::SetShaderParameterVector(void *param, int index, void *data)
{
    static_cast<PixelShader *>(param)->SetParameterVector(index, static_cast<const float *>(data));
}

// FUNCTION: 0x0053A8F0
void Graphics::GraphicsDriver::SetShaderParameterMatrix(void *param, int index, void *data)
{
    static_cast<PixelShader *>(param)->SetParameterMatrix(index, reinterpret_cast<int>(data));
}

// FUNCTION: 0x0053A910
void Graphics::GraphicsDriver::SetShaderParameterBool(void *param, int index, bool value)
{
    static_cast<PixelShader *>(param)->SetParameterBool(index, value);
}

// FUNCTION: 0x0053A930
void Graphics::GraphicsDriver::SetShaderParameterData(void *param, int index, void *data, int size)
{
    static_cast<PixelShader *>(param)->SetParameterData(reinterpret_cast<D3DDriver::ShaderParameter *>(index), data,
                                                        size);
}

// FUNCTION: 0x0053A950
void Graphics::GraphicsDriver::vfunction91(void *texture, void *a2, void *a3, void *a4, void *a5)
{
    ((Texture2D *)texture)->GetDynamicData((int)a2, (int *)a3, (LockedRect *)a4);
}

// FUNCTION: 0x0053A970
void *Graphics::GraphicsDriver::CreateFontGlyphBatch(int name, int sizeA, int sizeB, int flags)
{
    return new GraphicsStructures::FontGlyphBatch(*reinterpret_cast<const ECBase::ECString *>(name), this, sizeA, sizeB,
                                                  flags);
}

// FUNCTION: 0x0053AA00
void *Graphics::GraphicsDriver::LockBuffer(void *buffer, unsigned int offset, unsigned int size, unsigned int flags)
{
    D3DDriver::D3DVertexStream *stream = static_cast<D3DDriver::D3DVertexStream *>(buffer);
    if ((flags & 2) != 0 && !stream->t.flag)
    {
        stream->t.c = flags;
        stream->t.a = size;
        stream->t.b = offset;
        return static_cast<char *>(stream->GetShadowCopy()) + offset;
    }
    return stream->Lock(offset, size, flags);
}

// FUNCTION: 0x0053AA50
void Graphics::GraphicsDriver::UnlockBuffer(void *buffer)
{
    D3DDriver::D3DVertexStream *stream = static_cast<D3DDriver::D3DVertexStream *>(buffer);
    if ((stream->t.c & 2) != 0 && !stream->t.flag)
    {
        stream->t.c = 0;
        stream->t.b = 0;
        stream->t.a = 0;
        return;
    }
    stream->Unlock();
}

// FUNCTION: 0x0053AA80
void Graphics::GraphicsDriver::SetRenderTargetTexture(RenderTarget *target, int index, bool a, bool b)
{
    target->BindAsRenderTarget(index, a, b);
    target->flags |= 0x100;
}

// FUNCTION: 0x0053AAB0
void Graphics::GraphicsDriver::UploadTextureLevel(void *texture, int level, int *rect, int unused, void *data)
{
    Texture2D *tex = (Texture2D *)texture;
    LockedRect locked;
    tex->LockLevel(level, rect, &locked, (unsigned)data);
    memcpy(locked.bits, ((LockedRect *)unused)->bits, tex->lockedSpan);
    tex->UnlockLevel(level);
}

// FUNCTION: 0x0053AB10
void Graphics::GraphicsDriver::ApplyBrightnessContrastGamma(float brightness, float contrast, float gamma)
{
    unsigned short ramp[256];
    float a = (float)(contrast * 0.5235987901687622 + 0.7853981852531433);
    volatile float t = (float)tan((double)a);
    contrast = t;
    float invGamma = (float)(1.0 / gamma);
    unsigned int i = 0;
    do
    {
        float x = (float)i;
        x = (float)(x / 255.0);
        float p = (float)pow((double)x, (double)invGamma);
        float v = (float)((p - 0.5) * contrast + 0.5 + brightness);
        v = (v > 0.0f ? v : 0.0f) < 1.0f ? (v > 0.0f ? v : 0.0f) : 1.0f;
        ramp[i] = (unsigned short)(int)(v * 65535.0);
    } while (++i < 0x100);
    SetGammaRamp((const int *)ramp, (const int *)ramp, (const int *)ramp);
}

// FUNCTION: 0x0053AC50
void Graphics::GraphicsDriver::DestroyFontGlyphBatch(void *batch)
{
    delete static_cast<GraphicsStructures::FontGlyphBatch *>(batch);
}

// FUNCTION: 0x0053AC70
void Graphics::GraphicsDriver::SaveToFile(SwapChain *swapChain, const ECBase::ECString &path, int format, int mode,
                                          Rect rect, ECFileAccess::ImageTextInfo *info, bool asynchronous)
{
    const wchar_t *name = path.c_str();
    swapChain->SaveToFile(name, format, mode, rect, info, asynchronous, -1);
}

// FUNCTION: 0x0053ACD0
void Graphics::GraphicsDriver::SaveToFileOther(RenderTarget *target, const ECBase::ECString &path, int format,
                                               Rect rect, ECFileAccess::ImageTextInfo *info)
{
    const wchar_t *name = path.c_str();
    target->SaveToFile(name, format, rect, info);
}

namespace Homogeneous
{
using Math::Vector4f;

}

// FUNCTION: 0x0053AD20
bool __cdecl MaskedFlagsDiffer(unsigned int mask, unsigned int a, unsigned int b)
{
    return (mask & a) != (mask & b);
}

extern unsigned int g_randomState; // 0x00C31994

namespace GraphicsStructures
{
extern unsigned int ClothWindRandomSeed;

void __cdecl AddNodeTreeRenderFlags(ObjectNode *node, unsigned int flags);

} // namespace GraphicsStructures

namespace Graphics
{
// FUNCTION: 0x0053AD40
void IRenderableNode::SyncUmbraProperties(unsigned int oldFlags)
{
    Renderer::UmbraBinding *binding = static_cast<Renderer::UmbraBinding *>(umbraBlock);
    if (binding != 0)
    {
        Umbra::Object *object = binding->object;
        Umbra::Object *secondary = reinterpret_cast<Umbra::Object *>(binding->ref4);
        unsigned int newFlags = flags;
        if (MaskedFlagsDiffer(0x400, oldFlags, newFlags) || MaskedFlagsDiffer(0x100, oldFlags, newFlags) ||
            MaskedFlagsDiffer(0x200, oldFlags, newFlags))
        {
            bool visible = true;
            if (newFlags & 0x700)
            {
                visible = false;
            }
            object->set(0, visible);
            if (secondary != 0)
            {
                secondary->set(0, visible);
            }
        }
        if (binding->enabled)
        {
            newFlags = flags;
            if (MaskedFlagsDiffer(0x10, oldFlags, newFlags))
            {
                object->set(8, (bool)(~(newFlags >> 4) & 1));
            }
        }
    }
    stamp = -1;
}

} // namespace Graphics

namespace GraphicsStructures
{
using namespace Graphics;

}

// FUNCTION: 0x0053AE30
Graphics::IRenderableNode::~IRenderableNode()
{
    Renderer::UmbraBinding *binding = static_cast<Renderer::UmbraBinding *>(umbraBlock);
    if (binding != 0)
    {
        Umbra::ReferenceCount *object = reinterpret_cast<Umbra::ReferenceCount *>(binding->object);
        if (object != 0)
        {
            void *userPointer = object->getUserPointer();
            operator delete(userPointer);
            object->setUserPointer(0);
            object->release();
        }
        if (binding->ref4 != 0)
        {
            void *userPointer = binding->ref4->getUserPointer();
            if (userPointer != 0)
                operator delete(userPointer);
            binding->ref4->release();
            binding->ref4 = 0;
        }
        if (binding->ref8 != 0)
            binding->ref8->release();
        delete binding;
    }
    umbraBlock = 0;
}

// FUNCTION: 0x00868140
inline Graphics::GraphicsDriver::~GraphicsDriver()
{
}

// FUNCTION: 0x00868150
bool Graphics::GraphicsDriver::LoadMeshFromXFile(int, int, int, int, int, int, int)
{
    return false;
}

// From src/Rendering/0x00868180_Graphics_SwapChain_SwapChain.cpp
// FUNCTION: 0x00868180
inline Graphics::SwapChain::~SwapChain()
{
}

#pragma inline_depth(0)
void EmitGraphicsDriverDestructors(Graphics::GraphicsDriver *driver, Graphics::SwapChain *swapChain)
{
    driver->Graphics::GraphicsDriver::~GraphicsDriver();
    swapChain->Graphics::SwapChain::~SwapChain();
}
#pragma inline_depth()

// the exe folds this body with vfunction72 (0x0053A870)
int Graphics::GraphicsDriver::vfunction70(
    void *object, const std::basic_string<char, std::char_traits<char>, ECMemory::StringAllocator<char> > &name)
{
    typedef int(__thiscall * ObjectOperation)(
        void *, const std::basic_string<char, std::char_traits<char>, ECMemory::StringAllocator<char> > &);
    ObjectOperation *operations = *static_cast<ObjectOperation **>(object);
    return operations[2](object, name);
}

// the exe folds this trivial body with bytes 33c0c3cccccc (0x004137B0)
void *Graphics::GraphicsDriver::GetDevice()
{
    return 0;
}

// the exe folds this trivial body with bytes 33c0c3cccccc (0x004137B0)
void *Graphics::GraphicsDriver::GetUmbraRenderer()
{
    return 0;
}

// the exe folds this trivial body with bytes c20400cccccc (0x00455850)
void Graphics::GraphicsDriver::DestroyUmbraRenderer(void *)
{
}

// the exe folds this trivial body with bytes c20400cccccc (0x00455850)
void Graphics::GraphicsDriver::SetMaxAnisotropy(int)
{
}

// the exe folds this trivial body with bytes c20c00cccccc (0x0048D0A0)
void Graphics::GraphicsDriver::SetGammaRamp(int const *, int const *, int const *)
{
}

// the exe folds this trivial body with bytes c3cccccccccc (0x005BDCF0)
void Graphics::GraphicsDriver::FlushUmbraLines()
{
}

// the exe folds this trivial body with bytes c3cccccccccc (0x005BDCF0)
void Graphics::GraphicsDriver::vfunction8()
{
}

// the exe folds this trivial body with bytes c3cccccccccc (0x005BDCF0)
void Graphics::GraphicsDriver::vfunction9()
{
}

// the exe folds this trivial body with bytes b001c3cccccc (0x004137C0)
bool Graphics::GraphicsDriver::ResetDevice()
{
    return 1;
}

// the exe folds this trivial body with bytes 32c0c20c00cc (0x004137D0)
bool Graphics::GraphicsDriver::SetDisplayMode(int *, int *, bool)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c3cccccc (0x005C5E80)
bool Graphics::GraphicsDriver::ToggleFullscreen()
{
    return 0;
}

// the exe folds this trivial body with bytes 8bc1c3cccccc (0x0079AF30)
Graphics::GraphicsDriver *Graphics::GraphicsDriver::GetWrappedDriver()
{
    return this;
}

// the exe folds this trivial body with bytes b801000000c3 (0x0079B310)
int Graphics::GraphicsDriver::GetMaxAnisotropy()
{
    return 1;
}

// the exe folds this trivial body with GFxSpriteDef::GetWidth (0x0096BDE0)
float Graphics::GraphicsDriver::GetAspectCorrection()
{
    return 1.0f;
}
