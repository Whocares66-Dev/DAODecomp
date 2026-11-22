#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
struct RefObj { int pad0, pad4, pad8; int refs; int unk10, unk14; void FUN_009802B0(); };
struct CommandState { RefObj* node; void* other; unsigned char flags; void FUN_00980BA0(void*, unsigned char); };
void __fastcall FUN_00980BF0(CommandState*);
struct NodeValue {};
struct FUN_00980C80_owner { void FUN_00980E50(const FUN_00980C80_owner&); };
struct FUN_00939120_owner { bool FUN_00939120(const unsigned char*, NodeValue**, FUN_00980C80_owner*); };
struct GASString { RefObj* node; };
struct GASValue { GASString FUN_00983980(GASEnvironment*, int) const; };
struct Inner; struct GFxASCharacter; struct Arg;
struct StateContext { int pad[2]; Inner* inner; int padC[3]; GASEnvironment* env; GASValue* FUN_00983430(unsigned); };
struct Result { int refs; void FUN_0097B320(); __forceinline void Release() { if (--refs <= 0) { FUN_0097B320(); GMemory::Free(this); } } };
struct Ops { void (__thiscall *add)(GFxASCharacter*); void (__fastcall *release)(GFxASCharacter*,int); };
struct ScaleformTarget;
struct GFxASCharacter { virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual ScaleformTarget* vfunction17(); int unk4; Ops* ops; void FUN_0097B5D0(Arg*); Result* FUN_0097DC20(); };
struct Inner { GFxASCharacter* ToOuter(); };
struct Color { short a; char b,c,d,e; short pad6; };
struct ColorTransform { int a,b; Color color; };
struct ScaleformCommand {
 int unk0, kind; Result* ref; GFxASCharacter* object; ColorTransform transform; CommandState state; int unk2C; int tail0,tail1,tail2; int last;
 void FUN_0094E5F0(ScaleformTarget*);
};
void __fastcall FUN_00927540(ScaleformCommand*);
__forceinline void SetHandle(ScaleformCommand& cmd, GFxASCharacter* obj) {
 Result* ref=obj->FUN_0097DC20(); if(ref) ++ref->refs;
 if(cmd.ref) cmd.ref->Release();
 cmd.ref=ref;
 if(cmd.object) cmd.object->ops->release(cmd.object,0);
 cmd.object=0;
}
__forceinline void InitCommand(ScaleformCommand& cmd, int kind) {
 cmd.ref=0; cmd.object=0; cmd.transform.a=0; cmd.transform.b=0;
 cmd.transform.color.a=0; cmd.transform.color.b=0; cmd.transform.color.c=-1; cmd.transform.color.d=0; cmd.transform.color.e=0;
 cmd.state.FUN_00980BA0(0,0); cmd.tail0=0; cmd.tail1=0; cmd.tail2=0;
 cmd.unk0=0; cmd.kind=kind;
}
__forceinline void SetColor(ScaleformCommand& cmd, const ColorTransform& color) {
 cmd.transform=color; cmd.last=0;
}
__forceinline bool Lookup(FUN_00939120_owner* owner, GASEnvironment* env, NodeValue** key, CommandState* result) { return owner->FUN_00939120((unsigned char*)&env->unk78,key,(FUN_00980C80_owner*)result); }
// Looks up a value and dispatches color and value commands to the character.
// FUNCTION: 0x0096BEE0
void FUN_0096BEE0(StateContext* context) {
 FUN_00939120_owner* owner=(FUN_00939120_owner*)context->env->unk78;
 CommandState result; result.FUN_00980BA0(0,0);
 GASString key=context->FUN_00983430(0)->FUN_00983980(context->env,-1);
 if (key.node->unk14) {
  GASEnvironment* env=context->env;
  const unsigned char* type=(unsigned char*)&env->unk78;
  if(owner->FUN_00939120(type,(NodeValue**)&key,(FUN_00980C80_owner*)&result)) {
   GFxASCharacter* obj=context->inner->ToOuter();
   if(obj) obj->ops->add(obj);
   obj->FUN_0097B5D0(result.node ? (Arg*)((char*)result.node+0x10) : 0);
   GFxASCharacter* __restrict colorObj=obj;
   ColorTransform color; color.a=0x40000; color.b=0; color.color.a=0; color.color.b=0; color.color.c=-1; color.color.d=0; color.color.e=0;
   ScaleformCommand cmd; InitCommand(cmd,2); SetHandle(cmd,obj); SetColor(cmd,color);
   cmd.FUN_0094E5F0(colorObj->vfunction17());
   FUN_00927540(&cmd);
   ScaleformCommand cmd2; InitCommand(cmd2,3); SetHandle(cmd2,obj);
   ((FUN_00980C80_owner*)&cmd2.state)->FUN_00980E50(*(FUN_00980C80_owner*)&result); cmd2.last=0;
   cmd2.FUN_0094E5F0(obj->vfunction17()); FUN_00927540(&cmd2);
   obj->ops->release(obj,0);
  } else {
   GFxASCharacter* obj=context->inner->ToOuter();
   if(obj) obj->ops->add(obj);
   ColorTransform color; color.a=0x40000; color.b=0; color.color.a=0; color.color.b=0; color.color.c=-1; color.color.d=0; color.color.e=0;
   ScaleformCommand cmd; InitCommand(cmd,2); SetHandle(cmd,obj); SetColor(cmd,color);
   cmd.FUN_0094E5F0(obj->vfunction17());
   FUN_00927540(&cmd);
   obj->ops->release(obj,0);
  }
 }
 RefObj* node=key.node; if(--node->refs==0) node->FUN_009802B0(); FUN_00980BF0(&result);
}
