#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
// These auxiliary declarations differ between the published partial headers.
#define State GASFnCallState
#define GASValue GASFnCallValue
#define RefThingCtor GASFnCallRefThingCtor
#define GFxLogConstants GASFnCallLogConstants
#define GFxLogBase GASFnCallLogBase
#include "GASFnCall.h"  // verified class header (tools/adopt.py)
#undef GFxLogBase
#undef GFxLogConstants
#undef RefThingCtor
#undef GASValue
#undef State
// GASObjectInterface.h also defines a partial environment for its unused virtual signatures.
#define GASEnvironment GASObjectInterfaceEnvironment
#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
#undef GASEnvironment
class RefObj { public: char* text; int a,b,refs; void FUN_009802B0(); };
void FUN_00982CA0();
typedef int (__thiscall *ValueToClipFn)(void*, char*);
class Clip;
struct ClipVtable { void (__thiscall *addref)(Clip*); void (__fastcall *release)(Clip*, void*); };
class Clip { public: int pad[2]; ClipVtable* vtable; };
template<class T> struct GPtr {
 T* p;
 __forceinline GPtr() throw() : p(0) {}
 __forceinline GPtr& operator=(T* q) throw() { if(q) q->vtable->addref(q); if(p) p->vtable->release(p,0); p=q; return *this; }
};
typedef int (__thiscall *GetKindFn)(GASObjectInterface*);
typedef RefObj** (__thiscall *ValueToStringFn)(const GASValue*, RefObj**, GASEnvironment*, int);
typedef Clip* (__thiscall *FindClipFn)(GASEnvironment*, RefObj**, int);
void FUN_00983980();
void FUN_00934930();
class GASMovieClipLoader {};
void FUN_00983430();
typedef char* (__thiscall *GetArgumentFn)(GASFnCall*, unsigned);
class Loader { public: void FUN_00955770(Clip*, const char*, int, GASMovieClipLoader*); void FUN_00955550(const char*, const char*, GASEnvironment*, int, GASMovieClipLoader*); };
Loader* __fastcall FUN_00930D10(GASEnvironment*);
unsigned __fastcall FUN_0097B170(void*);
long __cdecl FUN_0094D430(char*, char**, bool);
class GASMovieClipLoaderProto { public: static void loadClip(GASFnCall*); };
// FUNCTION: 0x009BADD0
void GASMovieClipLoaderProto::loadClip(GASFnCall* state) {
 GASValue* result=((GASValue*)state->unk04); result->FUN_00983360(); result->type=2; *(unsigned char*)&result->data0=0;
 if(state->unk1C>=2) {
  GASMovieClipLoader* loader=0;
  if((*reinterpret_cast<GetKindFn**>(((GASObjectInterface*)state->unk08)))[2](((GASObjectInterface*)state->unk08))==0x19) loader=((GASObjectInterface*)state->unk08) ? (GASMovieClipLoader*)((char*)((GASObjectInterface*)state->unk08)-0x10) : 0;
  RefObj* name;
  reinterpret_cast<ValueToStringFn>(FUN_00983980)((GASValue*)reinterpret_cast<GetArgumentFn>(FUN_00983430)(state,0),&name,((GASEnvironment*)state->unk18),-1);
  GPtr<Clip> holder;
  Clip*& clip=holder.p;
  if(*reinterpret_cast<GetArgumentFn>(FUN_00983430)(state,1)==7) {
   holder=(Clip*)reinterpret_cast<ValueToClipFn>(FUN_00982CA0)(reinterpret_cast<GetArgumentFn>(FUN_00983430)(state,1),(char*)((GASEnvironment*)state->unk18));

  } else {
   RefObj* temp;
   holder=reinterpret_cast<FindClipFn>(FUN_00934930)(((GASEnvironment*)state->unk18),reinterpret_cast<ValueToStringFn>(FUN_00983980)((GASValue*)reinterpret_cast<GetArgumentFn>(FUN_00983430)(state,1),&temp,((GASEnvironment*)state->unk18),-1),0);

   RefObj* obj=temp; --obj->refs; if(!obj->refs) obj->FUN_009802B0();
  }
  if(clip) { const char* text=name->text; FUN_00930D10(((GASEnvironment*)state->unk18))->FUN_00955770(clip,text,0,loader); }
  else {
   struct { bool sensitive; char* end; RefObj* temp; } locals;
   locals.end=""; locals.sensitive=FUN_0097B170(((GASEnvironment*)state->unk18)->unk74)>6;
   const char* numericText=(*reinterpret_cast<ValueToStringFn>(FUN_00983980)((GASValue*)reinterpret_cast<GetArgumentFn>(FUN_00983430)(state,1),&locals.temp,((GASEnvironment*)state->unk18),-1))->text;
   int n=FUN_0094D430((char*)numericText,&locals.end,locals.sensitive);
   RefObj* obj=locals.temp; --obj->refs; if(!obj->refs) obj->FUN_009802B0();
   if(n==-1) { RefObj* obj=name; --obj->refs; if(!obj->refs) obj->FUN_009802B0(); return; }
   const char* text=name->text;
   const char* target=(*reinterpret_cast<ValueToStringFn>(FUN_00983980)((GASValue*)reinterpret_cast<GetArgumentFn>(FUN_00983430)(state,1),&locals.temp,((GASEnvironment*)state->unk18),-1))->text;
   FUN_00930D10(((GASEnvironment*)state->unk18))->FUN_00955550(target,text,((GASEnvironment*)state->unk18),0,loader);
   obj=locals.temp; --obj->refs; if(!obj->refs) obj->FUN_009802B0();
  }
  result=((GASValue*)state->unk04); result->FUN_00983360(); result->type=2; *(unsigned char*)&result->data0=1;
  if(clip) clip->vtable->release(clip,0);
  RefObj* obj=name; --obj->refs; if(!obj->refs) obj->FUN_009802B0();
 }
}


