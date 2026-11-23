#include "../../include/Renderer/EclipseUmbraCommander.h"

// FUNCTION: 0x0045C6C0
Renderer::EclipseUmbraCommander::EclipseUmbraCommander(void* owner)
    : Umbra::Commander(), owner((EclipseUmbraScene*)owner), v1(0), v2(0), v3(0)
{
    v1.VectorReserveIfLarger(0x200);
    v3.VectorReserveIfLarger(0x100);
    v2.VectorReserveIfLarger(0x400);
    flag = 0;
}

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
  if(g_depthPassColorWrite) { FBRenderTargetResource* resource=(FBRenderTargetResource*)GetPreallocatedResource(1); driver->CopyBackBufferToSurface(resource->target54,0); }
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
