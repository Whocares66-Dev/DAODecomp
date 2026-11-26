#include "ECBase/ECString.h"
#include "Renderer/FrameBufferInstruction.h"
#include "Renderer/FBIBindTarget.h"
#include "Renderer/FBIRunSemantic.h"
#include "Renderer/FBRenderTargetResource.h"
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Graphics/RenderTarget.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

// Local declarations avoid the legacy headers' incompatible string and vector stand-ins.
// These call sites construct ECString temporaries through 0x004C2480 and destroy
// them through 0x004C0DB0; retain the out-of-line engine string operations.
namespace Renderer {
class FrameBufferStage {
public:
 virtual ~FrameBufferStage();
 FrameBufferStage(const ECBase::ECString&, int);
 void AddFilter(unsigned);
 ECBase::ECString name;
 int event;
 bool filtersDirty;
 int filterIds[4];
};
class FrameBufferFilter {
public:
 virtual ~FrameBufferFilter();
 FrameBufferFilter(const ECBase::ECString&, const ECBase::ECString&);
 void* SetTextureParameter(const ECBase::ECString&, void*);
 void AddInstruction(void*);
 void* FindSemantic(wchar_t*);
 bool enabled4; char pad5[3];
 ECBase::ECString name;
 int instructions[4];
 void* material;
};
class FBIAssignFloat32 : public FrameBufferInstruction {
public:
 virtual void Execute();
 FBIAssignFloat32(FrameBufferFilter*, const wchar_t*, float);
 float* target;
 float value;
};
}

#pragma auto_inline(on)
namespace Renderer {
class FrameBufferEffect { public: void AddResource(void*); void AddStage(unsigned); };
void* __cdecl CreateFrameBufferResource(const wchar_t*, int);
namespace ShadowMaps {
struct Partition { char pad[0x6a0]; FBRenderTargetResource* resource; int pad6a4; FrameBufferStage* stage; char pad6ac[0x18]; FBIAssignFloat32* horizontal; FBIAssignFloat32* vertical; int pad6cc; };
struct PartitionDescription { float range; unsigned mapSize; int format; };
extern Partition* s_partitions;
extern unsigned s_partitionCount;
extern FrameBufferEffect* s_effect;
extern FBRenderTargetResource* s_temporaryTarget;
extern int s_mapSize,s_mapFormat;
extern PartitionDescription* s_partitionDescriptions;
void CreateBlurFilters();
}
}

namespace Multithreading {

}


template<class T> class FixedArray;
template<> class FixedArray<Graphics::RenderTarget*> {
public:
    static Graphics::RenderTarget* s_default;
};

extern Multithreading::Mutex g_renderTargetMutex;
extern int DAT_00c1e8d4;

namespace Renderer {
extern Graphics::RenderTarget** s_boundTargets;
void ReleaseRenderTargets(unsigned char release);
}

__forceinline Graphics::RenderTarget** BoundSlot(unsigned i)
{
    if (!(i < (unsigned)DAT_00c1e8d4)) {
        return &FixedArray<Graphics::RenderTarget*>::s_default;
    }
    return &Renderer::s_boundTargets[i];
}

namespace ECBase {

template<class T> class ECDynArray {
public:
    T* begin;
    T* end;
    static T s_default;
};
}

extern ECBase::ECDynArray<ECBase::ECString> DAT_00C1EB0C;

namespace Renderer {
bool IsFBEffectFileLoaded(ECBase::ECString* name);
}

// From src/Rendering/0x00454510_Renderer_ShadowMaps_CreateBlurFilters.cpp
// FUNCTION: 0x00454510
void Renderer::ShadowMaps::CreateBlurFilters() {
 static float s_initialBlurWidth = 1.0f;
 if (s_partitions && s_effect && !s_temporaryTarget) {
  s_temporaryTarget = (FBRenderTargetResource*)CreateFrameBufferResource(L"ISMTemporaryTarget",0);
  s_temporaryTarget->unk2C = s_mapSize;
  s_temporaryTarget->unk30 = s_mapSize;
  s_temporaryTarget->SetFormat(s_mapFormat);
  if (s_temporaryTarget->Create()) {
   s_effect->AddResource(s_temporaryTarget);
   for (unsigned i=0;i<s_partitionCount;++i) {

    s_partitions[i].stage = new FrameBufferStage(L"Filtering stage",11);
    FrameBufferFilter* h = new FrameBufferFilter(L"Horizontal filter",L"GaussianBlur");
    FrameBufferFilter* v = new FrameBufferFilter(L"Vertical filter",L"GaussianBlur");
    if (!h->enabled4 || !v->enabled4) { delete h; delete v; delete s_partitions[i].stage; s_partitions[i].stage=0; }
    else {
     s_partitions[i].horizontal = new FBIAssignFloat32(h,L"fBlurWidth",s_initialBlurWidth);
     s_partitions[i].vertical = new FBIAssignFloat32(v,L"fBlurWidth",s_initialBlurWidth);
     h->SetTextureParameter((const wchar_t*)L"Decal0",&s_partitions[i].resource->sync58);
     h->AddInstruction(s_partitions[i].horizontal);
     h->AddInstruction(new FBIAssignFloat32(h,L"fWindowWidth",(float)s_partitionDescriptions[i].mapSize));
     h->AddInstruction(new FBIBindTarget((RenderTarget*)s_temporaryTarget,0,0));
     h->AddInstruction(new FBIRunSemantic(h,h->FindSemantic(L"HBlurShadow"),s_temporaryTarget));
     v->SetTextureParameter((const wchar_t*)L"Decal0",&s_temporaryTarget->sync58);
     v->AddInstruction(s_partitions[i].vertical);
     v->AddInstruction(new FBIAssignFloat32(v,L"fWindowHeight",(float)s_partitionDescriptions[i].mapSize));
     v->AddInstruction(new FBIBindTarget((RenderTarget*)s_partitions[i].resource,0,0));
     v->AddInstruction(new FBIRunSemantic(v,v->FindSemantic(L"VBlurShadow"),s_partitions[i].resource));
     s_partitions[i].stage->AddFilter((unsigned)h); s_partitions[i].stage->AddFilter((unsigned)v); s_effect->AddStage((unsigned)s_partitions[i].stage);
    }
   }
  }
 }
}

// From src/Rendering/0x00455EC0_Renderer_ReleaseRenderTargets.cpp
// FUNCTION: 0x00455EC0
void __cdecl Renderer::ReleaseRenderTargets(unsigned char release)
{
    g_renderTargetMutex.Lock(-1);
    unsigned i = 0;
    do {
        if (*BoundSlot(i) != 0 && release != 0) {
            (*BoundSlot(i))->MarkUnbound();
        }
        Graphics::RenderTarget** p = BoundSlot(i);
        i = i + 1;
        *p = 0;
    } while (i < 5);
    g_renderTargetMutex.Unlock();
}

// From src/Rendering/0x00456280_Renderer_IsFBEffectFileLoaded.cpp
// FUNCTION: 0x00456280
bool Renderer::IsFBEffectFileLoaded(ECBase::ECString* name)
{
    unsigned i = 0;
    bool found = false;
    int count = DAT_00C1EB0C.begin == 0 ? 0 : (DAT_00C1EB0C.end - DAT_00C1EB0C.begin);
    while (!found) {
        ECBase::ECString* begin = DAT_00C1EB0C.begin;
        ECBase::ECString* end = DAT_00C1EB0C.end;
        if (i >= (unsigned)count) break;
        ECBase::ECString* other;
        if (begin == 0 || i >= (unsigned)(end - begin))
            other = &ECBase::ECDynArray<ECBase::ECString>::s_default;
        else
            other = begin + i;
        if (name->EqualsNoCase(other))
            found = true;
        ++i;
    }
    return found;
}
