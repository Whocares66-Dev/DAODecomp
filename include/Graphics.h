#pragma once

#include <wchar.h>
#include <stddef.h>
#include <xmmintrin.h>
#include "Renderer/RenderContext.h"
#include "Renderer/ShaderControlBooleans.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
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
bool __cdecl ProvideBufferParameter(int usage, bool flag, Renderer::RenderContext *renderContext, void **outData, unsigned int *outSize);
bool __cdecl ProvideShaderParameter(Graphics::MaterialParam *param, Renderer::RenderContext *renderContext,
                                    Graphics::MaterialParameterBlock *passBlock);
int __stdcall ParseDeviceStateName(ECBase::ECString *name);
void SetMaterialGlobalFlag(bool value);
struct __declspec(align(16)) Vec3
{
    float x;
    float y;
    float z;
};
class Renderable
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual Vec3 *GetPosition(Vec3 *out);
};
class IRenderable;
bool __cdecl CompareRenderablesByZDescending(IRenderable *a, IRenderable *b);
extern bool g_fogOverrideEnabled;
void SetFogOverride(const void *fog_or_null);
void SetForceSimplePixelShader(bool enable);
bool ProvideTextureParameter(int usage, Renderer::RenderContext *renderContext, void **outData, unsigned int *outSize);
class MaterialStateOverride;
unsigned long long ParseMaterialCategory(const wchar_t *token);
unsigned long long ParseMaterialCategories(const wchar_t *list);
bool __cdecl ProvideMatrixParameter(int usageId, Renderer::RenderContext *renderContext, Graphics::MaterialParam *parameter, Graphics::MaterialParameterBlock *arg4);
bool __cdecl ProvideFloatParameter(int usageId, Renderer::RenderContext *renderContext, Graphics::MaterialParam *parameter, Graphics::MaterialParameterBlock *arg4);
bool ProvideColorParameter(int usageId, Renderer::RenderContext *renderContext, Graphics::MaterialParam *parameter, Graphics::MaterialParameterBlock *arg4);
bool __cdecl ProvideVector4Parameter(int usageId, Renderer::RenderContext *renderContext, Graphics::MaterialParam *parameter, Graphics::MaterialParameterBlock *arg4);
bool __cdecl ProvideRemoteMaterialParams(int usageId, Renderer::RenderContext *renderContext, Graphics::MaterialParam *parameter, Graphics::MaterialParameterBlock *arg4);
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
