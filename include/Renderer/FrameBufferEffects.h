#pragma once
#include "ECBase/ECString.h"
#include "Renderer/ClearColor.h"
#include <windows.h>
#include "Multithreading/ScopedLock.h"
#include "D3DDriver/D3DViewport.h"
// Some material headers already supply the graphics memory-footprint interface.
namespace Graphics {}
__if_not_exists(Graphics::IMemoryFootprint) {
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
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/GraphicsDriver.h"
namespace Graphics {
class RenderTarget : public General::Token, public IMemoryFootprint {
public:
    virtual ~RenderTarget() {}
    virtual int vf04();
    virtual int vf08();
    virtual void BindAsRenderTarget(int index, bool colour, bool depth) = 0;
    virtual void MarkUnbound() = 0;
    virtual void SaveToFile() = 0;
    virtual void vf18() = 0;
    float f8, fC;
    IViewport* viewport;
    unsigned flags14;
    int width;
    int height;
};
void* __cdecl GetCurrentDriver();
GraphicsDriver* __cdecl GetSubmitDriver();
}
namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual int vf24();
};
}
#include "Stub.h"
class Resources;
namespace Gff4 {
struct Field { unsigned unk0; unsigned short type, unk6; unsigned offset; };
class ListReader {
public:
    char* dataPtr; void* image; unsigned imageSize; unsigned elemSize;
    void GetStructElement(void* out, unsigned index);
    __forceinline void Set(char* ptr, void* img, unsigned sz, unsigned ty) { dataPtr=ptr; image=img; imageSize=sz; elemSize=ty; }
};
}
namespace General { class SafePointer { public: void* Assign(void* target); }; }
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    T* p;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}
class ResourceHandle : public General::SafePointer {
public:
    Multithreading::SynchSafePointer<int> ptr;
    int unk4;
    ResourceHandle& operator=(const ResourceHandle& p);
};
namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    ResourceHandle Load(void* name, int flags, unsigned char allowAsync);
    ResourceHandle Load(const ECBase::ECString& name, int flags, unsigned char allowAsync);
};
}
namespace SmartData {
class TokenData {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(ECBase::ECString* out, unsigned token);
};
class TokenManager {
public:
    int pad0; TokenData data4;
    void SetObject(unsigned token, void* obj);
    static TokenManager* Get();
};
}

#include "Renderer/FrameBufferEffect.h"

namespace Renderer {
class FrameBufferResource;
class ICameraInternal { public: void ApplyViewport(); };
class FBRenderTargetResource {
public:
    virtual void vf00(); virtual bool Create(); virtual void vf08();
    virtual void vf0C(int flags); virtual void vf10(); virtual void SetFormat(int format);
    int pad4[10]; int field2C, field30;
    int pad34[8]; Graphics::RenderTarget* target54;
    int pad58[6]; int unk70; int pad74;
    FBRenderTargetResource(const ECBase::ECString& name);
    void SetTextureParam8(float value); void SetTextureParamC(float value);
};
class FrameBufferEffects {
public:
    ECBase::ECDynArray<FrameBufferEffect*> effects;
    unsigned char enabled;
    FrameBufferEffects(unsigned reserve);
    ~FrameBufferEffects();
    static void ForgetBoundTarget(void* target);
    static void DrawFilterQuad(void* filter, void* semantic);
    static void __cdecl OnResize(int width,int height,int targetWidth,int targetHeight,unsigned char force);
    void SendEvent(void* arg);
    FrameBufferEffect* Find(ECBase::ECString* name);
    static void ClearTargets();
    static void TriggerEvent(int event);
    void BlendValuesFrom(void* other,float t);
    static void RemoveAutoClearTarget(void* target);
    void Sort();
    unsigned LoadAndAdd(void* name,bool enabled);
    void Add(void* effect,unsigned char sort);
    void DeleteAll();
    static void LoadFile(Resources* resource,FrameBufferEffects* manager);
    static void Shutdown();
    static void CreatePreallocatedResource();
    static void SetAreaColorCurve(void* name);
    static void ClearAreaColorCurve();
    static void Startup(void* device,void* initialEffects);
    __forceinline unsigned Size() const { return (unsigned)effects.size(); }
    __forceinline FrameBufferEffect** Data() {
        FrameBufferEffect** p=effects.RawFirst();
        if (Size()!=0) {
            if (p>effects.RawLast()) _invalid_parameter_noinfo();
            if (p>=effects.RawLast()) _invalid_parameter_noinfo();
            return p;
        }
        return 0;
    }
    static void* s_fullScreenQuad;
    static void* s_fullScreenQuadVertexBuffer;
    static int s_mainWidth,s_mainHeight;
    static float s_viewportScaleX,s_viewportScaleY;
    static unsigned char s_started;
    static Graphics::GraphicsDriver* s_driver;
    static FBRenderTargetResource** s_preallocatedResources;
};
struct TreeNode { TreeNode* f0; TreeNode* f4; TreeNode* f8; };
extern FixedArray<unsigned int> s_boundTargets;
extern unsigned char g_effectPassFlag;
void __cdecl SetEffectPassFlag(); void __cdecl ClearEffectPassFlag();
void* __cdecl ResolveCamera(void* node);
int __cdecl LoadFrameBufferEffects(void* fileName,void* effectsOut);
int __cdecl LoadFrameBufferEffects(const ECBase::ECString& fileName,void* effectsOut);
FrameBufferEffect* LoadFBEffectFromGFF(void* gffStruct);
extern ECBase::ECDynArray<unsigned int>* s_pendingFBEffectRequests;
extern std::map<ECBase::ECString,void*> s_sharedTargets;  // name to shared render target (value type INFERRED)
extern ResourceHandle g_areaColorCurveTexture,g_defaultColorCurveTexture;
void __cdecl LoadFBEffectFileByName(void* fileName);
void __cdecl CreateFullScreenQuad();
}
namespace std { void _Sort(Renderer::FrameBufferEffect** first,Renderer::FrameBufferEffect** last,int ideal,int pred); }
extern Multithreading::Mutex g_renderTargetMutex;
extern ECBase::ECDynArray<void*> g_autoClearResources;  // the FBRenderTargetResource* the auto-clear pass walks
extern Graphics::RenderTarget* g_mainRenderTarget;
extern Eclipse::IGraphicsInternal* g_graphics;
extern unsigned char g_frameEffectsEnabled;
extern Renderer::FrameBufferEffects g_loadedFrameBufferEffects,g_screenFrameBufferEffects;
extern Renderer::FrameBufferEffects* g_currentFrameBufferEffects;
extern Renderer::TreeNode* DAT_00C1EA84;
extern int DAT_00C1EA88;
