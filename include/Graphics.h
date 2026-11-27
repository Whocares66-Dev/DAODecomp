#pragma once

#include <wchar.h>
#include <stddef.h>
#include <xmmintrin.h>
#include "Renderer/RenderContext.h" // verified class header (tools/adopt.py)
#include "Renderer/ShaderControlBooleans.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#include "Math/VectorUA4f.h"
#include "Graphics/IBaseObject.h"

namespace ECBase {
class ECString;
}

struct Vec4;

class Sink {
public:
  virtual void s0();
  virtual void s1();
  virtual void s2();
  virtual void s3();
  virtual void s4();
  virtual void s5();
  virtual void s6();
  virtual void s7();
  virtual void Set(Vec4 *v, int size, int arg);
};

// The free functions and the few helper classes of namespace Graphics that
// nothing else declares yet.
namespace Graphics {
class MaterialParameterBlock;
class MaterialParam;
bool __cdecl IsValidResourceName(const ECBase::ECString &name);
bool __cdecl ProvideBufferParameter(int usage, bool flag, void *renderContext,
                                    void **outData, unsigned int *outSize);
bool __cdecl
ProvideShaderParameter(Graphics::MaterialParam *param,
                       Renderer::RenderContext *renderContext,
                       Graphics::MaterialParameterBlock *passBlock);
int __stdcall ParseDeviceStateName(ECBase::ECString *name);
void SetMaterialGlobalFlag(bool value);
struct __declspec(align(16)) Vec3 {
  float x;
  float y;
  float z;
};
class Renderable {
public:
  virtual void vf00();
  virtual void vf04();
  virtual void vf08();
  virtual Vec3 *GetPosition(Vec3 *out);
};
bool __cdecl CompareRenderablesByZDescending(void *a, void *b);
extern bool g_fogOverrideEnabled;
void SetFogOverride(const void *fog_or_null);
void SetForceSimplePixelShader(bool enable);
bool ProvideTextureParameter(int usage, void *renderContext, void **outData,
                             unsigned int *outSize);
class MaterialStateOverride;
unsigned long long ParseMaterialCategory(const wchar_t *token);
unsigned long long ParseMaterialCategories(const wchar_t *list);
bool __cdecl ProvideMatrixParameter(int usageId, void *renderContext,
                                    void *parameter, int arg4);
bool __cdecl ProvideFloatParameter(int usageId, void *renderContext,
                                   void *parameter, int arg4);
bool ProvideColorParameter(int usageId, void *renderContext, void *parameter,
                           int arg4);
bool __cdecl ProvideVector4Parameter(int usageId, void *renderContext,
                                     Sink *parameter, int arg4);
bool __cdecl ProvideRemoteMaterialParams(int usageId, void *renderContext,
                                         void *parameter, int arg4);
unsigned int __stdcall ParseDeviceStateValue(void *value);
int __stdcall ParseSamplerStateName(void *name);
unsigned int __stdcall ParseSamplerStateValue(void *value);
bool GetMaterialGlobalFlag();
void *GetDirectDriver(void);
void *GetCurrentDriver();
class GraphicsDriver;
GraphicsDriver *GetSubmitDriver();
void SetMultiProcessorMode(bool multiProcessor);
void SelectRenderThreadDriver(bool threaded);
void SetMaterialGlobalFlag(unsigned value);
void __stdcall SetMaterialGlobalFlag(int flag);
} // namespace Graphics
