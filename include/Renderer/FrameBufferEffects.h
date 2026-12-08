#pragma once
#include "ECBase/ECString.h"
#include "Renderer/ClearColor.h"
#include <windows.h>
#include "Multithreading/ScopedLock.h"
#include "D3DDriver/D3DViewport.h"
// Some material headers already supply the graphics memory-footprint interface.
namespace Graphics
{
class Batch;
}
__if_not_exists(Graphics::IMemoryFootprint)
{
#include "Graphics/IMemoryFootprint.h"
}
#include <xutility>
#include "dao_vc8_intrin.h"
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
} // namespace Graphics
#include "Eclipse/IGraphicsInternal.h"
class Resources;
#include "Gff4/Field.h"
#include "Gff4/ListReader.h"
#include "Multithreading/SynchSafePointer.h"

#include "Renderer/FrameBufferEffect.h"
namespace Graphics { class ICamera; }
namespace Graphics { class RenderStream; }
namespace Gff4 { class StructReader; }

namespace Renderer
{
class FrameBufferResource;
class FBRenderTargetResource;
class FrameBufferFilter;
class FrameBufferEffects
{
  public:
    ECBase::ECDynArray<FrameBufferEffect *> effects;
    unsigned char enabled;
    FrameBufferEffects(unsigned reserve);
    ~FrameBufferEffects();
    static void ForgetBoundTarget(Graphics::RenderTarget *target);
    static void DrawFilterQuad(FrameBufferFilter *filter, Graphics::MaterialSemantic *semantic);
    static void __cdecl OnResize(int width, int height, int targetWidth, int targetHeight, unsigned char force);
    void SendEvent(int event);
    FrameBufferEffect *Find(ECBase::ECString *name);
    static void ClearTargets();
    static void TriggerEvent(int event);
    void BlendValuesFrom(FrameBufferEffects *other, float t);
    static void RemoveAutoClearTarget(FBRenderTargetResource *target);
    void Sort();
    unsigned LoadAndAdd(ECBase::ECString *name, bool enabled);
    void Add(FrameBufferEffect *effect, unsigned char sort);
    void DeleteAll();
    static void LoadFile(Resources *resource, FrameBufferEffects *manager);
    static void Shutdown();
    static void CreatePreallocatedResource();
    static void SetAreaColorCurve(ECBase::ECString *name);
    static void ClearAreaColorCurve();
    static void Startup(Graphics::GraphicsDriver *device, ECBase::ECString *initialEffects);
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
    static Graphics::Batch *s_fullScreenQuad;
    static Graphics::RenderStream *s_fullScreenQuadVertexBuffer;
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
extern FixedArray<Graphics::RenderTarget *> s_boundTargets;
extern unsigned char g_effectPassFlag;
void __cdecl SetEffectPassFlag();
void __cdecl ClearEffectPassFlag();
int __cdecl LoadFrameBufferEffects(const ECBase::ECString &fileName, ECBase::ECDynArray<FrameBufferEffect *> *effectsOut);
FrameBufferEffect *LoadFBEffectFromGFF(Gff4::StructReader *gffStruct);
class FBEffectRequest;
extern ECBase::ECDynArray<FBEffectRequest *> *s_pendingFBEffectRequests;
extern WStringMap<Multithreading::SynchSafePointer<Graphics::Texture> > s_sharedTargets;
extern Multithreading::SynchSafePointer<Graphics::Texture> g_areaColorCurveTexture, g_defaultColorCurveTexture;
void __cdecl LoadFBEffectFileByName(ECBase::ECString *fileName);
void __cdecl CreateFullScreenQuad();
} // namespace Renderer
extern Multithreading::Mutex g_renderTargetMutex;
extern ECBase::ECDynArray<Renderer::FBRenderTargetResource *> g_autoClearResources; // the FBRenderTargetResource* the
                                                                                    // auto-clear pass walks
extern Graphics::RenderTarget *g_mainRenderTarget;
extern Eclipse::IGraphicsInternal *g_graphics;
extern bool g_frameEffectsEnabled;
extern Renderer::FrameBufferEffects g_loadedFrameBufferEffects, g_screenFrameBufferEffects;
extern Renderer::FrameBufferEffects *g_currentFrameBufferEffects;
extern Renderer::TreeNode *DAT_00C1EA84;
extern int DAT_00C1EA88;

// Free functions defined in FrameBufferEffects.cpp, declared here once for all users.
namespace Renderer
{
void SetFlag_0xC1E8B7(unsigned char);
} // namespace Renderer

namespace Renderer
{
int ParseFBEffectEvent(const wchar_t *);
} // namespace Renderer
