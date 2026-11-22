#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include <windows.h>
struct RefObj { char pad[12]; int refs; void FUN_009802B0() throw(); };
struct GASValue { unsigned char type; char pad1,pad2,pad3; int data,unk8,unkC; GASValue FUN_00983FA0(GASEnvironment*,int) throw(); int* FUN_00983980(int*,GASEnvironment*,int) const throw(); ~GASValue() throw() { if(type>=5) ((Value*)this)->FUN_00983360(); } };
struct Argument;
struct MatrixValues { Value v[6]; };
void __stdcall FUN_00402A20(void*,unsigned,int,void (__fastcall*)(Value*));
namespace Stub { __forceinline void __fastcall ClearByte_0x0(Value* value) { value->type=0; } }
struct RCPtr;
struct StringManager { RefObj* FUN_009803E0(const char*,int) throw(); };
struct EnvData { char pad[0x23c]; StringManager strings; __forceinline RefObj* MakeString(const RCPtr&); };
struct Buffer { unsigned size; int unk4; volatile LONG refs; char text[1]; };
int** __fastcall FUN_0090F280(int**) throw();
struct RCPtr { Buffer* p; void FUN_0090F970(const char*) throw(); };
struct StringView { const char* text; unsigned length; };
__forceinline StringView GetView(const RCPtr& str) {StringView view; view.length=str.p->size&0x7fffffff; view.text=str.p->text; return view;}
__forceinline RefObj* EnvData::MakeString(const RCPtr& str) {_ReadWriteBarrier(); StringManager* manager=&strings; StringView view=GetView(str); return manager->FUN_009803E0(view.text,view.length);}
struct FUN_00982E40 { char pad[4]; Value* result; char* object; char padC[12]; GASEnvironment* env; void Run(const char*,int,int) throw(); bool FUN_00982E20(int) throw(); };

struct ScaleformObject { MatrixValues* FUN_009C4B20(Argument*,MatrixValues*) throw(); };
struct Text { const char** p; };
void __stdcall FUN_00416DA0(char*,int,int,void (__thiscall*)(void*));
void __fastcall FUN_0091F910(void*);
void __fastcall FUN_0091F990(void*);
// Formats the six matrix components as a string.
// FUNCTION: 0x009C5070
void FUN_009C5070(FUN_00982E40* self) throw() {
 if (!self->FUN_00982E20(15)) { self->Run("Matrix",0,0); return; }
 if (!self->object) return;
 char* object=self->object-16;
 if (!object) return;
 int valueStorage[24];
 Value* values=(Value*)valueStorage;
 FUN_00402A20(values,16,6,Stub::ClearByte_0x0);
 ((ScaleformObject*)object)->FUN_009C4B20((Argument*)((char*)self->env+0x78),(MatrixValues*)values);
 Text texts[6];
 ((GASValue&)values[0]).FUN_00983FA0(self->env,0).FUN_00983980((int*)&texts[0],self->env,6);
 ((GASValue&)values[1]).FUN_00983FA0(self->env,0).FUN_00983980((int*)&texts[1],self->env,6);
 ((GASValue&)values[2]).FUN_00983FA0(self->env,0).FUN_00983980((int*)&texts[2],self->env,6);
 ((GASValue&)values[3]).FUN_00983FA0(self->env,0).FUN_00983980((int*)&texts[3],self->env,6);
 ((GASValue&)values[4]).FUN_00983FA0(self->env,0).FUN_00983980((int*)&texts[4],self->env,6);
 ((GASValue&)values[5]).FUN_00983FA0(self->env,0).FUN_00983980((int*)&texts[5],self->env,6);
 RCPtr str; FUN_0090F280((int**)&str);
 str.FUN_0090F970("(a="); str.FUN_0090F970(*texts[0].p);
 str.FUN_0090F970(", b="); str.FUN_0090F970(*texts[1].p);
 str.FUN_0090F970(", c="); str.FUN_0090F970(*texts[2].p);
 str.FUN_0090F970(", d="); str.FUN_0090F970(*texts[3].p);
 str.FUN_0090F970(", tx="); str.FUN_0090F970(*texts[4].p);
 str.FUN_0090F970(", ty="); str.FUN_0090F970(*texts[5].p); str.FUN_0090F970(")");
 EnvData* envData=(EnvData*)self->env->unk78;
 RefObj* p=envData->MakeString(str); ++p->refs;
 Value* out=self->result; if(out->type>=5) out->FUN_00983360(); out->type=5; *(RefObj**)(out->pad+3)=p; ++p->refs; int* count=&p->refs; --*count; if(*count==0) p->FUN_009802B0();
 Buffer* b=str.p; if(InterlockedExchangeAdd(&b->refs,-1)-1==0) GMemory::Free(b);
 FUN_00416DA0((char*)texts,4,6,(void (__thiscall*)(void*))FUN_0091F910);
 FUN_00416DA0((char*)values,16,6,(void (__thiscall*)(void*))FUN_0091F990);
}







