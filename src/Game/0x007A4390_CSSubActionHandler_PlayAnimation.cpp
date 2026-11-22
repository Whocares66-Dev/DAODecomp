#include <xmmintrin.h>
struct __declspec(align(16)) Vector3 { float x,y,z,w; };
// Supplement the partial CDataArrays interface in SubAction.h until these
// nonvirtual accessors are available there. No data or vtable slots are added.
#define GetFlag(indexDecl) GetFlag(indexDecl); \
    int GetInteger(unsigned index); \
    float GetFloat(unsigned index); \
    Vector3* GetVector(unsigned index); \
    void SetInteger(unsigned index, int value)
#include "SubAction.h"
#undef GetFlag
class CCCreature;
class Animation { public: int BlendLength(int,float); };
class CCObject { public:
 virtual void vf0(); virtual void vf4(); virtual void vf8(); virtual void vfC(); virtual CCCreature* ReturnThis();
 virtual void vf14(); virtual void vf18(); virtual void vf1c(); virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2c(); virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3c(); virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4c(); virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5c(); virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6c(); virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7c(); virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8c(); virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9c(); virtual void vfa0(); virtual void vfa4(); virtual void vfa8(); virtual void vfac(); virtual void Play(int,float,float,bool);
 int AnimationLength(int); unsigned char IsAnimationLooping(int); int GetPlayingAnimation();
 char pad[0x41d]; unsigned char unk421;
};
class CCCreature : public CCObject { public: int AnimationStepLength(int); void AdjustControllerInteractionCount(bool); void DropWalk(); };
namespace GdaTables { bool __cdecl HasAnimName(int); int __cdecl GetAnimTransitionTo(unsigned); }

class AnimationPlacement { public: AnimationPlacement(); bool unk0, unk1; short pad2; int pad4, pad8, padC; Vector3 position; float unk20, unk24; };
class CSSubActionHandler { public: int PlayAnimation(SubAction*,CCCreature*); static void __cdecl ApplyAnimationPlacement(CCCreature*,int,void*); };
// FUNCTION: 0x007A4390
int CSSubActionHandler::PlayAnimation(SubAction* action, CCCreature* owner) {
 CSSubActionHandler* volatile self=this;
 CDataArrays* data=action->data;
 if (!owner || !data) return -3;
 int anim=data->GetInteger(0);
 if (!anim || !GdaTables::HasAnimName(anim)) return -3;
 bool adjust=data->GetFlag(5)==1;
 int blend=data->GetFlag(3);
 int started=data->GetFlag(0);
 int count=data->GetInteger(2);
 int next=data->GetInteger(4);
 bool transition; if (data->GetFlag(4)==1 || (transition=false, next!=0)) transition=true;
 int length;
 if (!started) {
  if (!transition) length=owner->AnimationStepLength(anim); else length=owner->AnimationLength(anim);
  float speed=1.0f;
  if (data->GetFloat(3)>0.0f) { speed=data->GetFloat(3); length=(int)(length/speed); }
  if (blend==1) length-=((Animation*)owner)->BlendLength(length,-2.0f);
  if (!owner->IsAnimationLooping(anim)) action->durationMs=length; else { data->SetInteger(3,1); action->durationMs=length*count; }
  if (next!=GdaTables::GetAnimTransitionTo(anim) && next) data->SetInteger(5,data->GetInteger(5)>100 ? data->GetInteger(5):100);
  if (!data->GetFlag(6) || anim!=owner->GetPlayingAnimation()) {
   float rate=2.5f; int mode=data->GetInteger(7); if(mode==1) rate=3.0f; else if(mode==2) rate=-1.0f;
   owner->Play(anim,speed,rate,true);
   AnimationPlacement placement;
   placement.unk24=data->GetFloat(1);
   placement.unk1=data->GetFlag(1)==1;
   placement.unk0=data->GetFlag(2)==1;
   *(__m128*)&placement.position=*(__m128*)data->GetVector(1);
   placement.unk20=data->GetFloat(2);
   ApplyAnimationPlacement(owner,length,&placement);
  }
  CCCreature* creature=owner->ReturnThis(); if(creature) { if(adjust) creature->AdjustControllerInteractionCount(false); creature->DropWalk(); }
  data->SetFlag(0,1);
 }
 int remaining=((int (__thiscall *)(CSSubActionHandler*,SubAction*))SubAction::RemainingMs)(self, action);
 int limit=data->GetInteger(6);
 if(adjust && remaining-limit<=0) { CCCreature* creature=owner->ReturnThis(); if(creature) creature->AdjustControllerInteractionCount(true); data->SetFlag(5,0); }
 int state=data->GetInteger(3); int delay=data->GetInteger(5); volatile int result=0;
 if(remaining-delay<=0) {
  switch(state) {
  case 2: { (volatile int&)length=1; return 1; }
  case 1:
   if(count>=0) {
   data->SetInteger(5,0);
   if(transition) { int target=GdaTables::GetAnimTransitionTo(anim); int length=owner->AnimationStepLength(target); action->durationMs=action->elapsedMs+length; data->SetInteger(3,2); data->SetInteger(0,target); owner->Play(target,1.0f,-2.0f,true); return result; }
   { (volatile int&)length=1; return 1; }
   }
   { (volatile int&)length=2; return (volatile int&)length; }
  case 0:
   if(!owner->unk421) {
    int target=GdaTables::GetAnimTransitionTo(anim); if(!next) next=target;
    if(transition && (delay>0 || next!=target)) owner->Play(next,1.0f,(float)(1000.0/delay),true);
    data->SetInteger(5,0); int length=owner->AnimationLength(next);
    if(owner->IsAnimationLooping(next)) { if(transition) { action->durationMs=action->elapsedMs+length*count; data->SetInteger(0,next); data->SetInteger(3,1); return result; } }
    else if(transition) { data->SetInteger(0,next); action->durationMs=action->elapsedMs+length; data->SetInteger(3,2); return result; }
   }
   result=1; break;
  default: result=-3; return result;
  }
 }
 return result;
}
