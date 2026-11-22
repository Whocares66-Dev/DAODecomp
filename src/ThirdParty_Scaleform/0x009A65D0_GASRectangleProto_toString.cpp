#include <windows.h>
#include "GASEnvironment.h"  // verified class header (tools/adopt.py)

struct RefObj { char* text; int a,b; volatile int refs; void FUN_009802B0() throw(); };
struct Buffer { unsigned size; int a; volatile LONG refs; char text[1]; };
int** __fastcall FUN_0090F280(int**) throw();
struct RCPtr { Buffer* p;  void FUN_0090F970(const char*) throw();  };
struct StringRef { RefObj* p;  };
typedef void (__thiscall *Callback)(void*);
void __stdcall FUN_00416DA0(char*,int,int,Callback);
void __fastcall FUN_0091F910(void*);
void __fastcall FUN_0091F990(void*);

struct GASValue { unsigned char type; int data0, data1, data2; GASValue() throw() { type=0; }  void FUN_00983360() throw(); int* FUN_00983980(int*,GASEnvironment*,int) const throw(); };
struct Slice { const char* text; unsigned len; };
struct Receiver { RefObj* FUN_009803E0(Slice) throw(); };
struct GASStringContext { char pad[0x23c]; Receiver receiver; };

struct ScaleformWrapper { void SetProperties(void*,int*) throw(); };
struct RectangleCallState { int a; GASValue* result; char* object; char pad[12]; GASEnvironment* env; bool FUN_00982E20(int) throw(); void FUN_00982E40(const char*,int,int) throw(); };
class GASRectangleProto { public: static void toString(void*); };
// FUNCTION: 0x009A65D0
void GASRectangleProto::toString(void* param) {
 RectangleCallState* s=(RectangleCallState*)param;
 if (!s->FUN_00982E20(17)) { s->FUN_00982E40("Rectangle",0,0); return; }
 ScaleformWrapper* self=s->object ? (ScaleformWrapper*)(s->object-16) : 0;
 if (self) {
  GASValue values[4];
  self->SetProperties(&s->env->unk78,(int*)values);
  struct { RCPtr str; StringRef strings[4]; } local;
  values[0].FUN_00983980((int*)&local.strings[0],s->env,6);
  values[1].FUN_00983980((int*)&local.strings[1],s->env,6);
  values[2].FUN_00983980((int*)&local.strings[2],s->env,6);
  values[3].FUN_00983980((int*)&local.strings[3],s->env,6);
  FUN_0090F280((int**)&local.str.p);
  local.str.FUN_0090F970("(x="); local.str.FUN_0090F970(local.strings[0].p->text);
  local.str.FUN_0090F970(", y="); local.str.FUN_0090F970(local.strings[1].p->text);
  local.str.FUN_0090F970(", width="); local.str.FUN_0090F970(local.strings[2].p->text);
  local.str.FUN_0090F970(", height="); local.str.FUN_0090F970(local.strings[3].p->text);
  local.str.FUN_0090F970(")");
  GASStringContext* context=(GASStringContext*)s->env->unk78;
  Buffer* b=local.str.p; unsigned len=b->size & 0x7fffffff; const char* text=b->text; Slice slice; slice.len=len; slice.text=text; RefObj* obj=context->receiver.FUN_009803E0(slice);
  ++obj->refs;
  GASValue* result=s->result;
  if (result->type>=5) result->FUN_00983360();
  result->type=5; *(RefObj**)&result->data0=obj; ++obj->refs;
  if (--obj->refs==0) obj->FUN_009802B0();
  Buffer* q=local.str.p; if (InterlockedExchangeAdd(&q->refs,-1)-1==0) GMemory::Free(q);
  FUN_00416DA0((char*)local.strings,4,4,(Callback)FUN_0091F910);
  FUN_00416DA0((char*)values,16,4,(Callback)FUN_0091F990);
 }
}







