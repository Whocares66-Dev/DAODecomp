// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <float.h>
#include "GFxLoader.h"
#include "dao_vc8_intrin.h"
struct RefObj { int pad[3]; int refs; void FUN_009802B0(); };
struct FUN_009804B0Receiver { RefObj* FUN_009804B0(const char*); };
#pragma pack(push,4)
struct Value { unsigned char type; unsigned char pad1, pad2, pad3; int data[3]; void FUN_00983360(); };
#pragma pack(pop)
struct Input;
struct ContextData { char pad[0x23c]; FUN_009804B0Receiver receiver; };
struct Context { char pad[0x78]; ContextData* data; bool FUN_0093DA90(RefObj**, Value*, int, bool); };
struct Movie { virtual void f00(); virtual void f01(); virtual void f02(); virtual void f03(); virtual void f04(); virtual void f05(); virtual void f06(); virtual void f07(); virtual void f08(); virtual void f09(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual Context* f23(); };
class GFxMovieRoot { public: char pad0[0x10]; GFxSharedState state; char pad14[0x10]; Movie* unk24; void FUN_0094E7A0(Input*, Value*); void FUN_00958090(RefObj**,Value*,int); bool SetVariable(const char*,Input*,int); };
// FUNCTION: 0x0095A3B0
bool GFxMovieRoot::SetVariable(const char* name, Input* input, int mode) {
 if (!unk24) return false;
 const char* path = name;
 if (!path) {
  if (state.GetLog()) state.GetLog()->LogError("Error: NULL pathToVar passed to SetVariable/SetDouble()\n");
  return false;
 }
 unsigned int old, tmp;
 _controlfp_s(&old,0,0); _controlfp_s(&tmp,0,0x30000);
 Context* context = unk24->f23(); _ReadWriteBarrier(); ContextData* data = context->data; _ReadWriteBarrier(); RefObj* r = data->receiver.FUN_009804B0(path); Input* in = input; _ReadWriteBarrier(); name = (const char*)r; ++r->refs;
 Value v; v.type=0; FUN_0094E7A0(in,&v);
 bool result = unk24->f23()->FUN_0093DA90((RefObj**)&name,&v,0,mode==0);
 if ((!result && mode != 0) || mode == 2) FUN_00958090((RefObj**)&name,&v,mode);
 if(v.type>=5) v.FUN_00983360();
 RefObj* ref = (RefObj*)name; --ref->refs; _ReadWriteBarrier(); if(ref->refs==0) ref->FUN_009802B0();
 _controlfp_s((unsigned int*)&input,old,0x30000); return result;
}






