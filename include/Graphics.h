#pragma once

#include <wchar.h>
#include <stddef.h>
#include <xmmintrin.h>
#include "Renderer/RenderContext.h"
#include "dao_vc8_intrin.h"
#include "Math/VectorUA4f.h"
#include "Graphics/IBaseObject.h"

namespace ECBase
{
class ECString;
}

// The free functions and the few helper classes of namespace Graphics that
// nothing else declares yet.
namespace Graphics
{
class MaterialParameterBlock;
class MaterialParam;
bool __cdecl IsValidResourceName(const ECBase::ECString &name);
bool __cdecl ProvideBufferParameter(int usage, bool flag, Renderer::RenderContext *renderContext, void **outData,
                                    unsigned int *outSize);
bool __cdecl ProvideShaderParameter(Graphics::MaterialParam *param, Renderer::RenderContext *renderContext,
                                    Graphics::MaterialParameterBlock *passBlock);
int __stdcall ParseDeviceStateName(ECBase::ECString *name);
void SetMaterialGlobalFlag(bool value);
class IRenderable;
bool __cdecl CompareRenderablesByZDescending(IRenderable *a, IRenderable *b);
extern bool g_fogOverrideEnabled;
// What a cutscene's fog action passes to SetFogOverride (EC::Cutscene::Actor::ActionSetFog::Update 0x007CE6F0 builds
// it in an aligned frame; SetFogOverride 0x005389B0 copies the colour with movaps and the three scalars).
// The colour is four floats, copied as one __m128: no array member (the caller's frame has no /GS cookie).
struct __declspec(align(16)) FogOverride
{
    union {
        struct
        {
            float red, green, blue, alpha;
        };
        __m128 color; // +0x00
    };
    float intensity; // +0x10
    float cap;       // +0x14
    float zenith;    // +0x18
};
void SetFogOverride(const FogOverride *fog_or_null);
void SetForceSimplePixelShader(bool enable);
bool ProvideTextureParameter(int usage, Renderer::RenderContext *renderContext, void **outData, unsigned int *outSize);
class MaterialStateOverride;
unsigned long long ParseMaterialCategory(const wchar_t *token);
unsigned long long ParseMaterialCategories(const wchar_t *list);
bool __cdecl ProvideMatrixParameter(int usageId, Renderer::RenderContext *renderContext,
                                    Graphics::MaterialParam *parameter, Graphics::MaterialParameterBlock *passBlock);
bool __cdecl ProvideFloatParameter(int usageId, Renderer::RenderContext *renderContext,
                                   Graphics::MaterialParam *parameter, Graphics::MaterialParameterBlock *passBlock);
bool ProvideColorParameter(int usageId, Renderer::RenderContext *renderContext, Graphics::MaterialParam *parameter,
                           Graphics::MaterialParameterBlock *passBlock);
bool __cdecl ProvideVector4Parameter(int usageId, Renderer::RenderContext *renderContext,
                                     Graphics::MaterialParam *parameter, Graphics::MaterialParameterBlock *passBlock);
bool __cdecl ProvideRemoteMaterialParams(int usageId, Renderer::RenderContext *renderContext,
                                         Graphics::MaterialParam *parameter,
                                         Graphics::MaterialParameterBlock *passBlock);
unsigned int __stdcall ParseDeviceStateValue(void *value);
int __stdcall ParseSamplerStateName(void *name);
unsigned int __stdcall ParseSamplerStateValue(void *value);
bool GetMaterialGlobalFlag();
class GraphicsDriver;
GraphicsDriver *GetDirectDriver(void);
GraphicsDriver *GetCurrentDriver();
GraphicsDriver *GetSubmitDriver();
void SetMultiProcessorMode(bool multiProcessor);
void SelectRenderThreadDriver(bool threaded);
} // namespace Graphics
