// Isolate incompatible dependency declarations in the verified legacy headers.
#include "Renderer/FrameBufferInstruction.h"
#define FrameBufferInstruction FilterFrameBufferInstruction
#define ECString FilterECString
// The original call sites also prove reference forms of these pointer-ABI calls.
#define AddInstruction(arg) AddInstruction(arg); FrameBufferFilter(const std::wstring&, const std::wstring&); void* SetTextureParameter(const std::wstring&, void*)
#include "Renderer/FrameBufferFilter.h"
#undef AddInstruction
#undef ECString
#undef FrameBufferInstruction
#define FrameBufferInstruction BindFrameBufferInstruction
#include "Renderer/FBIBindTarget.h"
#undef FrameBufferInstruction
#define FrameBufferInstruction SemanticFrameBufferInstruction
#include "Renderer/FBIRunSemantic.h"
#undef FrameBufferInstruction
typedef std::wstring BlurString;
#define std StageStd
#define Refresh() Refresh(); FrameBufferStage(const ::BlurString&, int)
#include "Renderer/FrameBufferStage.h"
#undef Refresh
#undef std
#define FrameBufferFilter AssignFrameBufferFilter
#define FrameBufferInstruction AssignFrameBufferInstruction
#include "Renderer/FBIAssignFloat32.h"
#undef FrameBufferInstruction
#undef FrameBufferFilter
#define std ResourceStd
#include "Renderer/FBRenderTargetResource.h"
#undef std
// The native library string used by ECString is separate from legacy std::wstring.
#define wstring NativeWideString
#define vector NativeVector
#define _Vector_iterator NativeVectorIterator
#include "ECBase/ECString.h"
#undef _Vector_iterator
#undef vector
#undef wstring

#pragma auto_inline(on)
namespace Renderer {
class FrameBufferEffect { public: void AddResource(void*); void AddStage(unsigned); };
void* __cdecl CreateFrameBufferResource(const wchar_t*, int);
class ShadowMaps { public:
 struct Partition { char pad[0x6a0]; FBRenderTargetResource* resource; int pad6a4; FrameBufferStage* stage; char pad6ac[0x18]; FBIAssignFloat32* horizontal; FBIAssignFloat32* vertical; int pad6cc; };
 struct PartitionDescription { float range; unsigned mapSize; int format; };
 static Partition* s_partitions; static unsigned s_partitionCount; static FrameBufferEffect* s_effect; static FBRenderTargetResource* s_temporaryTarget; static int s_mapSize,s_mapFormat; static PartitionDescription* s_partitionDescriptions;
 static void CreateBlurFilters();
};
}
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
     s_partitions[i].horizontal = new FBIAssignFloat32((AssignFrameBufferFilter*)h,L"fBlurWidth",s_initialBlurWidth);
     s_partitions[i].vertical = new FBIAssignFloat32((AssignFrameBufferFilter*)v,L"fBlurWidth",s_initialBlurWidth);
     h->SetTextureParameter((const wchar_t*)L"Decal0",&s_partitions[i].resource->sync58);
     h->AddInstruction(s_partitions[i].horizontal);
     h->AddInstruction(new FBIAssignFloat32((AssignFrameBufferFilter*)h,L"fWindowWidth",(float)s_partitionDescriptions[i].mapSize));
     h->AddInstruction(new FBIBindTarget((RenderTarget*)s_temporaryTarget,0,0));
     h->AddInstruction(new FBIRunSemantic(h,h->FindSemantic(L"HBlurShadow"),s_temporaryTarget));
     v->SetTextureParameter((const wchar_t*)L"Decal0",&s_temporaryTarget->sync58);
     v->AddInstruction(s_partitions[i].vertical);
     v->AddInstruction(new FBIAssignFloat32((AssignFrameBufferFilter*)v,L"fWindowHeight",(float)s_partitionDescriptions[i].mapSize));
     v->AddInstruction(new FBIBindTarget((RenderTarget*)s_partitions[i].resource,0,0));
     v->AddInstruction(new FBIRunSemantic(v,v->FindSemantic(L"VBlurShadow"),s_partitions[i].resource));
     s_partitions[i].stage->AddFilter((unsigned)h); s_partitions[i].stage->AddFilter((unsigned)v); s_effect->AddStage((unsigned)s_partitions[i].stage);
    }
   }
  }
 }
}


