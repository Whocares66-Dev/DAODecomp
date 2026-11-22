#include <stdlib.h>
#include <xmmintrin.h>
#define push_back __declspec(noalias) push_back
#define GetVectorRange __declspec(noalias) GetVectorRange
#include <Renderer/FrameBufferEffects.h>
#undef GetVectorRange
#undef push_back
#include <Renderer/IUmbraRenderer.h>
struct __declspec(align(16)) Vector3 { float x,y,z,w; Vector3(); };
struct __declspec(align(16)) Vector4 { float x,y,z,w; };
struct Matrix4x4 { float m[16]; };
namespace Graphics {
struct ExternalDeviceCaps { int pad0[5]; bool unk14; };
class ICamera { public:
virtual void vf00();
virtual void vf04();
virtual void vf08();
virtual void vf0C();
virtual void vf10();
virtual void vf14();
virtual void vf18();
virtual void vf1C();
virtual void vf20();
virtual void vf24();
virtual void vf28();
virtual void GetForward(Vector3*);
virtual void GetUp(Vector3*);
virtual void vf34();
virtual void GetPosition(Vector3*);
};
class IBaseObject { public:
virtual void vf00();
virtual void vf04();
virtual void vf08();
virtual void vf0C();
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
virtual void vf38();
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
virtual void vf70();
virtual void vf74();
virtual void vf78();
virtual void vf7C();
virtual void vf80();
virtual void vf84();
virtual void vf88();
virtual void vf8C();
virtual void vf90();
virtual void vf94();
virtual void vf98();
virtual void SetFlags(unsigned);
virtual void vfA0();
virtual unsigned GetFlags();
};
class IRenderable { public: virtual void vf00(); virtual Core* GetNodes(); };
class IAnimatable { public: virtual void vf00(); };
}
namespace GraphicsStructures { class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject {}; }
namespace Graphics {
class IRenderableNode { public:
virtual void vf00();
virtual void vf04();
virtual void vf08();
virtual void vf0C();
virtual void vf10();
virtual void vf14();
virtual void vf18();
virtual int GetKind();
virtual void vf20();
virtual void vf24();
virtual void vf28();
virtual void vf2C();
virtual void vf30();
virtual void vf34();
virtual void vf38();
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
virtual void vf70();
virtual void vf74();
virtual void vf78();
virtual void vf7C();
virtual void vf80();
virtual Graphics::IRenderable* GetOwnerRenderable();
int pad4[8]; unsigned flags;
};
class GraphicsDriver { public:
virtual void vf00();
virtual void vf04();
virtual void vf08();
virtual void vf0C();
virtual void vf10();
virtual void vf14();
virtual void vf18();
virtual void vf1C();
virtual void vf20();
virtual void vf24();
virtual void vf28();
virtual void Clear(unsigned);
virtual void SetClearColor(float,float,float,float);
virtual void vf34();
virtual void vf38();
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
virtual void vf70();
virtual void vf74();
virtual void vf78();
virtual void vf7C();
virtual void vf80();
virtual void vf84();
virtual void vf88();
virtual void vf8C();
virtual void vf90();
virtual void vf94();
virtual void vf98();
virtual void SetRenderState(unsigned,unsigned);
virtual void vfA0();
virtual void vfA4();
virtual ExternalDeviceCaps* GetMesh();
virtual void vfAC();
virtual void vfB0();
virtual void vfB4();
virtual void vfB8();
virtual void vfBC();
virtual void vfC0();
virtual void vfC4();
virtual void vfC8();
virtual void CopyBackBufferToSurface(RenderTarget*,int);
};
}
namespace Renderer { class Renderer { public: void SetClearFlags(unsigned*); void Clear(); }; }
namespace Eclipse { class IGraphics { public:
virtual void vf00();
virtual void vf04();
virtual void vf08();
virtual void vf0C();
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
virtual void vf38();
virtual void vf3C();
virtual void vf40();
virtual void vf44();
virtual void vf48();
virtual void vf4C();
virtual void vf50();
virtual void vf54();
virtual void vf58();
virtual void vf5C();
virtual Renderer::Renderer* GetRenderer();
virtual void vf64();
virtual void vf68();
virtual void vf6C();
virtual void vf70();
virtual void vf74();
virtual void vf78();
virtual void vf7C();
virtual void vf80();
virtual void vf84();
virtual void vf88();
virtual void vf8C();
virtual void vf90();
virtual void vf94();
virtual void vf98();
virtual void vf9C();
virtual void vfA0();
virtual void vfA4();
virtual void vfA8();
virtual void vfAC();
virtual void vfB0();
virtual void vfB4();
virtual void vfB8();
virtual void vfBC();
virtual void vfC0();
virtual void vfC4();
virtual void vfC8();
virtual void vfCC();
virtual void vfD0();
virtual void vfD4();
virtual void vfD8();
virtual void vfDC();
virtual void vfE0();
virtual void vfE4();
virtual void vfE8();
virtual void vfEC();
virtual void vfF0();
virtual void vfF4();
virtual bool IsGameRenderingEnabled();
}; }
struct UserPointer { Graphics::IRenderableNode* node; Graphics::IBaseObject* object; };
namespace Umbra { class Commander { public:
 class OcclusionQuery { public: int getIndex(); bool getWaitForResult(); void setResult(bool,int); };
 class Instance { public: UserPointer* getUserPointer(); };
 class Viewer { public: void getProjectionMatrix(Matrix4x4*,int); void getCellToCameraMatrix(Matrix4x4*); };
 virtual ~Commander(); int unk4;
 OcclusionQuery* getOcclusionQuery(); Instance* getInstance(); Viewer* getViewer(); const char* getTextMessage(); void getLine3D(Vector3*,Vector3*,Vector4*);
}; }
namespace Renderer {
extern bool g_umbraSkippedForMultiGpu;
class EclipseUmbraScene { public: int pad0[10]; Graphics::ICamera* camera; };
class EclipseUmbraCommander : public Umbra::Commander { public:
 virtual ~EclipseUmbraCommander(); virtual void command(unsigned int); void FlushQueries();
 EclipseUmbraScene* owner; unsigned char flag;
 std::vector<unsigned> v1; ECBase::ECDynArray<unsigned> v2; std::vector<unsigned> v3;
};
void* __cdecl GetPreallocatedResource(int);
unsigned __cdecl GetMinOfLimits();
}
extern Renderer::IUmbraRenderer* g_pUmbraRenderer;
extern bool g_depthPassColorWrite,g_rendererSceneEnabled,g_inUmbraDepthPass,g_umbraDrawDisabled;
// FUNCTION: 0x0045C8E0
void Renderer::EclipseUmbraCommander::command(unsigned cmd) {
 unsigned clearFlags;
 switch(cmd) {
 case 0: v2.Clear(false); return;
 case 0x80: if (!g_umbraSkippedForMultiGpu) g_pUmbraRenderer->BeginQuery(getOcclusionQuery()->getIndex()); return;
 case 0x81: if (!g_umbraSkippedForMultiGpu) g_pUmbraRenderer->EndQuery(getOcclusionQuery()->getIndex()); return;
 case 0x82: if (!g_umbraSkippedForMultiGpu) {
  int result=0; bool ok=g_pUmbraRenderer->GetQueryResult(getOcclusionQuery()->getIndex(),&result,getOcclusionQuery()->getWaitForResult());
  getOcclusionQuery()->setResult(ok,result);
 } else getOcclusionQuery()->setResult(true,1000); return;
 case 0x83: if (!g_umbraSkippedForMultiGpu) {
  if (!flag) { g_pUmbraRenderer->BeginBatch(); flag=1; }
  g_pUmbraRenderer->DrawQuery(getOcclusionQuery());
 } return;
 case 0x90: {
  UserPointer* p=getInstance()->getUserPointer();
  if (!g_umbraSkippedForMultiGpu || g_depthPassColorWrite) {
   if(p->node) { v1.push_back((unsigned&)p->node); return; }
   if(g_depthPassColorWrite) {
    GraphicsStructures::Object* object=static_cast<GraphicsStructures::Object*>(p->object);
    Graphics::IRenderableNode** begin; Graphics::IRenderableNode** end;
    Core* nodes=object->GetNodes(); nodes->GetVectorRange(&begin,&end);
    for(Graphics::IRenderableNode** it=begin;it<end;++it) {
     Graphics::IRenderableNode* node=*it;
     if(node->GetKind()==1 && !(node->flags&0x400)) v3.push_back((unsigned&)node);
    }
   }
  }
 } return;
 case 0xa0: {
  g_inUmbraDepthPass=true;
  if(g_rendererSceneEnabled) {
   Graphics::GraphicsDriver* driver=(Graphics::GraphicsDriver*)Graphics::GetCurrentDriver();
   if(g_depthPassColorWrite) {
    driver->SetClearColor(0.34463998675346375f,0.99609375f,0.9960841536521912f,1.0f);
    driver->Clear(3);
   } else driver->Clear(2);
   if(GetMinOfLimits()>0 || driver->GetMesh()->unk14) driver->SetRenderState(0x1e,1);
  }
 } return;
 case 0xa1: {
  if(flag) { g_pUmbraRenderer->EndBatch(); flag=0; }
  Graphics::GraphicsDriver* driver=(Graphics::GraphicsDriver*)Graphics::GetCurrentDriver();
  if(g_depthPassColorWrite) { FrameBufferResource* resource=(FrameBufferResource*)GetPreallocatedResource(1); driver->CopyBackBufferToSurface(resource->target54,0); }
  driver->SetRenderState(0x20,0xf);
  if(g_rendererSceneEnabled && !g_umbraDrawDisabled) {
   clearFlags=1;
   ((Eclipse::IGraphics*)g_graphics)->GetRenderer()->SetClearFlags(&clearFlags);
   ((Eclipse::IGraphics*)g_graphics)->GetRenderer()->Clear();
   if(((Eclipse::IGraphics*)g_graphics)->IsGameRenderingEnabled()) FrameBufferEffects::ClearTargets();
  }
  g_inUmbraDepthPass=false;
 } return;
 case 0x91: FlushQueries(); return;
 case 0x20: {
  Umbra::Commander::Viewer* viewer=getViewer();
  Matrix4x4 projection,cellToCamera;
  viewer->getProjectionMatrix(&projection,2); viewer->getCellToCameraMatrix(&cellToCamera);
  Vector4 position; position.x=0.0f;position.y=0.0f;position.z=0.0f;
  Vector4 forward; forward.x=0.0f;forward.y=0.0f;forward.z=0.0f;
  Vector4 up; up.x=0.0f;up.y=0.0f;up.z=0.0f;
  owner->camera->GetPosition((Vector3*)&position);owner->camera->GetForward((Vector3*)&forward);owner->camera->GetUp((Vector3*)&up);
  Vector4 target;
  *(__m128*)&target=_mm_add_ps(*(__m128*)&position,*(__m128*)&forward);
  g_pUmbraRenderer->SetCamera(&cellToCamera,&projection,&position,&target,&up);
 } return;
 case 0x30: {
  UserPointer* p=getInstance()->getUserPointer();
  if(p->node) {
   if(p->node->flags&0x400) return;
   Graphics::IRenderable* renderable=p->node->GetOwnerRenderable();
   GraphicsStructures::Object* object=static_cast<GraphicsStructures::Object*>(renderable);
   if(renderable && object) {
    Graphics::IBaseObject* base=object;
    if(!(base->GetFlags()&0x20) && p->node->GetKind()!=0x15) base->SetFlags(0x20);
   }
   v2.push_back((unsigned&)p->node);
  } else {
   GraphicsStructures::Object* object=static_cast<GraphicsStructures::Object*>(p->object);
   Graphics::IBaseObject* base=(Graphics::IBaseObject*)((char*)object+8);
   if((base->GetFlags()&1) && !(base->GetFlags()&2)) {
    base->SetFlags(0x20);
    Graphics::IRenderableNode** begin;Graphics::IRenderableNode** end;
    object->GetNodes()->GetVectorRange(&begin,&end);
    for(Graphics::IRenderableNode** it=begin;it<end;++it) {
     if(!((*it)->flags&0x400) && (*it)->GetKind()!=0x15) v2.push_back((unsigned&)*it);
    }
   }
  }
 } return;
 case 0x60: { wchar_t text[254]; const char* message=getTextMessage(); mbstowcs(text,message,255); } return;
 case 0x62: {
  Vector3 points[2]; Vector4 color;
  color.x=0.0f;color.y=0.0f;color.z=0.0f;color.w=0.0f;
  getLine3D(points,points+1,&color);g_pUmbraRenderer->DrawLine(points,points+1,&color);
 } return;
 }
}
