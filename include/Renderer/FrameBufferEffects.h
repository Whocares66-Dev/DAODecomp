#pragma once
#include "ECBase/ECString.h"
#include "Renderer/ClearColor.h"
#include <windows.h>
#include "Multithreading/ScopedLock.h"
#include "D3DDriver/D3DViewport.h"
// Some material headers already supply the graphics memory-footprint interface.
namespace Graphics
{
}
__if_not_exists(Graphics::IMemoryFootprint)
{
#include "Graphics/IMemoryFootprint.h"
}
#include <xutility>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

#include <vector>
#include <map>
#include "ECBase/ECDynArray.h"
#include "FixedArray.h"
#include "Graphics/MaterialSemantic.h"
namespace Graphics
{
class MaterialObjectInstance;
} // namespace Graphics
#include "Graphics/GraphicsDriver.h"
#include "Graphics/RenderTarget.h"
namespace Graphics
{
class Texture;
void *__cdecl GetCurrentDriver();
GraphicsDriver *__cdecl GetSubmitDriver();
} // namespace Graphics
#include "Eclipse/IGraphicsInternal.h"
#include "Stub.h"
class Resources;
#include "Gff4/Field.h"
#include "Gff4/ListReader.h"
#include "Multithreading/SynchSafePointer.h"

#include "Renderer/FrameBufferEffect.h"

namespace Renderer
{
class FrameBufferResource;
class FBRenderTargetResource;
class FrameBufferEffects
{
  public:
    ECBase::ECDynArray<FrameBufferEffect *> effects;
    unsigned char enabled;
    FrameBufferEffects(unsigned reserve);
    ~FrameBufferEffects();
    static void ForgetBoundTarget(void *target);
    static void DrawFilterQuad(void *filter, void *semantic);
    static void __cdecl OnResize(int width, int height, int targetWidth, int targetHeight, unsigned char force);
    void SendEvent(void *arg);
    FrameBufferEffect *Find(ECBase::ECString *name);
    static void ClearTargets();
    static void TriggerEvent(int event);
    void BlendValuesFrom(void *other, float t);
    static void RemoveAutoClearTarget(void *target);
    void Sort();
    unsigned LoadAndAdd(void *name, bool enabled);
    void Add(void *effect, unsigned char sort);
    void DeleteAll();
    static void LoadFile(Resources *resource, FrameBufferEffects *manager);
    static void Shutdown();
    static void CreatePreallocatedResource();
    static void SetAreaColorCurve(void *name);
    static void ClearAreaColorCurve();
    static void Startup(void *device, void *initialEffects);
    __forceinline unsigned Size() const
    {
        return (unsigned)effects.size();
    }
    __forceinline FrameBufferEffect **Data()
    {
        FrameBufferEffect **p = effects.RawFirst();
        if (Size() != 0)
        {
            if (p > effects.RawLast())
                _invalid_parameter_noinfo();
            if (p >= effects.RawLast())
                _invalid_parameter_noinfo();
            return p;
        }
        return 0;
    }
    static void *s_fullScreenQuad;
    static void *s_fullScreenQuadVertexBuffer;
    static int s_mainWidth, s_mainHeight;
    static float s_viewportScaleX, s_viewportScaleY;
    static unsigned char s_started;
    static Graphics::GraphicsDriver *s_driver;
    static FBRenderTargetResource **s_preallocatedResources;
};
struct TreeNode
{
    TreeNode *f0;
    TreeNode *f4;
    TreeNode *f8;
};
extern FixedArray<unsigned int> s_boundTargets;
extern unsigned char g_effectPassFlag;
void __cdecl SetEffectPassFlag();
void __cdecl ClearEffectPassFlag();
void *__cdecl ResolveCamera(void *node);
int __cdecl LoadFrameBufferEffects(void *fileName, void *effectsOut);
int __cdecl LoadFrameBufferEffects(const ECBase::ECString &fileName, void *effectsOut);
FrameBufferEffect *LoadFBEffectFromGFF(void *gffStruct);
extern ECBase::ECDynArray<unsigned int> *s_pendingFBEffectRequests;
extern std::map<ECBase::ECString, Multithreading::SynchSafePointer<int> > s_sharedTargets;
extern Multithreading::SynchSafePointer<void> g_areaColorCurveTexture, g_defaultColorCurveTexture;
void __cdecl LoadFBEffectFileByName(void *fileName);
void __cdecl CreateFullScreenQuad();
} // namespace Renderer
extern Multithreading::Mutex g_renderTargetMutex;
extern ECBase::ECDynArray<void *> g_autoClearResources; // the FBRenderTargetResource* the auto-clear pass
                                                        // walks
extern Graphics::RenderTarget *g_mainRenderTarget;
extern Eclipse::IGraphicsInternal *g_graphics;
extern unsigned char g_frameEffectsEnabled;
extern Renderer::FrameBufferEffects g_loadedFrameBufferEffects, g_screenFrameBufferEffects;
extern Renderer::FrameBufferEffects *g_currentFrameBufferEffects;
extern Renderer::TreeNode *DAT_00C1EA84;
extern int DAT_00C1EA88;
