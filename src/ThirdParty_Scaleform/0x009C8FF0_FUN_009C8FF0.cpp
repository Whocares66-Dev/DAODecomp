#include "GRefCountBaseImpl.h"
#include <string.h>
struct GASGlobalContext { int unk0[4]; };
class GASEnvironment { public: GASGlobalContext* global; };
class GASObjectInterface { public: virtual ~GASObjectInterface() throw(); int unk4; };
class GASObject : public GRefCountBaseImpl, public GASObjectInterface { public: void vfunction13(GASEnvironment*, void*, void*, void*); int pad18[6]; };
namespace GRenderer { class Cxform { int pad[8]; }; }
class GASColorTransformObject : public GASObject { public: GRenderer::Cxform cxform; };
template<class T, class U> class GASPrototype : public T { public: int pad50[7]; GASPrototype(U*, GASObject*, int*) throw(); virtual ~GASPrototype() throw(); };
namespace GMemory { void* __stdcall Alloc(unsigned); }
class GASCFunctionObject { public: int pad[13]; GASCFunctionObject(GASEnvironment*, int, int*) throw();
 __forceinline static void* operator new(unsigned size) throw() { void* mem=GMemory::Alloc(size); if(mem) { ((int*)mem)[1]=0x56471e89; ((int*)mem)[2]=0x9fe1234a; } return mem; }
};
namespace GMemory { void* __stdcall Alloc(unsigned); }
inline void* operator new(unsigned, void* p) { return p; }
struct Unknown980BD0 { int pad[3]; void FUN_00980BD0(int,unsigned char); };
struct State { int pad[3]; };
void __fastcall FUN_00980BF0(State*);
struct Value { unsigned char type; int pad[3]; void FUN_00983360(); };
struct FUN_00982C80 { void* Run(int*); };
struct Entry { int pad[3]; int refs; void FUN_009802B0(); __forceinline void Release() { if (--refs == 0) FUN_009802B0(); } };
Entry* __fastcall FUN_00980310(unsigned**, void*, const char*, int, unsigned);
__forceinline Entry* Intern(unsigned** self, const char* key, int length, unsigned flags) { return ((Entry* (__thiscall *)(unsigned**, const char*, int, unsigned))FUN_00980310)(self,key,length,flags); }
__forceinline Entry* InternLiteral(GASGlobalContext* global, const char* key) { char* manager=(char*)(global+1); return ((Entry* (__thiscall *)(unsigned**, const char*, int, unsigned))FUN_00980310)((unsigned**)(manager+0x22c),key,strlen(key),0); }
struct Method { const char* name; int* fn; };
extern Method DAT_00B5423C[];
class GASColorTransformProto : public GASPrototype<GASColorTransformObject,GASEnvironment> { public: GASColorTransformProto(GASEnvironment*, GASObject*, int*) throw(); virtual ~GASColorTransformProto() throw(); };
// Initializes the color transform prototype and its property names.
// FUNCTION: 0x009C8FF0
GASColorTransformProto::GASColorTransformProto(GASEnvironment* env, GASObject* obj, int* value) throw() : GASPrototype<GASColorTransformObject,GASEnvironment>(env,obj,value) {
 int i=0;
 for (; DAT_00B5423C[i].name; ++i) {
  unsigned char flags=6;
  GASCFunctionObject* function=new GASCFunctionObject(env,(int)obj,DAT_00B5423C[i].fn);
  Unknown980BD0 state; state.FUN_00980BD0((int)function,0);
  Value v; ((FUN_00982C80*)&v)->Run((int*)&state);
  Entry* e=InternLiteral(env->global,DAT_00B5423C[i].name); ++e->refs;
  ((GASObject*)((char*)this+0x10))->GASObject::vfunction13(env,&e,&v,&flags);
  e->Release();
  if (v.type>=5) v.FUN_00983360();
  FUN_00980BF0((State*)&state);
 }
#define PROP(n,name) unsigned char flags##n=2; Value v##n; v##n.type=4; v##n.pad[0]=0; Entry* e##n=InternLiteral(env->global,name); ++e##n->refs; ((GASObject*)((char*)this+0x10))->GASObject::vfunction13(env,&e##n,&v##n,&flags##n); e##n->Release(); if(v##n.type>=5) v##n.FUN_00983360();
 PROP(0,"redMultiplier"); PROP(1,"greenMultiplier"); PROP(2,"blueMultiplier"); PROP(3,"alphaMultiplier"); PROP(4,"redOffset"); PROP(5,"greenOffset"); PROP(6,"blueOffset"); PROP(7,"alphaOffset"); PROP(8,"rgb");
#undef PROP
}
