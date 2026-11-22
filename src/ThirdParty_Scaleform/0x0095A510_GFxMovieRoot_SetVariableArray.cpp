#include <float.h>
#include <intrin.h>
#include <new>

struct RefObj { int pad[3]; int refs; void FUN_009802B0(); };
struct FUN_009804B0Receiver { RefObj* FUN_009804B0(const char*); RefObj* FUN_009804E0(const wchar_t*); };

struct Context; struct Object; struct Input { int data[4]; };
#pragma pack(push,4)
struct Value { unsigned char type; unsigned char pad1, pad2, pad3; union { int i; double d; RefObj* ref; } data; int pad; void FUN_00983360(); Object* FUN_00983120(Context*); void FUN_00984200(Object*); };
#pragma pack(pop)
struct ObjectInterface { virtual void f0(); virtual void f1(); virtual int f2(); };
struct Object { int pad0[2]; struct Interface { void (__fastcall *add)(Object*); void (__fastcall *release)(Object*,int); } *iface; int padC; ObjectInterface objectIface; int pad14[9]; unsigned size; void FUN_009B67F0(int); void FUN_009B6000(int,unsigned char*); };
struct ContextData { int pad[0x23c/4]; FUN_009804B0Receiver receiver; };
__forceinline RefObj* Intern(ContextData* data, const char* text) { return ((FUN_009804B0Receiver*)((char*)data+0x23c))->FUN_009804B0(text); }
struct Context { int pad[0x78/4]; ContextData* data; bool FUN_0093D7E0(RefObj**,Value*,int,int,int,int); bool FUN_0093DA90(RefObj**,Value*,int,bool); };
struct GFxHolder; struct GASArrayObject : Object { GASArrayObject(GFxHolder*) throw(); };
struct Movie { virtual void f00(); virtual void f01(); virtual void f02(); virtual void f03(); virtual void f04(); virtual void f05(); virtual void f06(); virtual void f07(); virtual void f08(); virtual void f09(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual Context* f23(); };
namespace GMemory { void* __stdcall Alloc(unsigned); }
class GFxMovieRoot { public: int pad[9]; Movie* unk24; int pad28[(0x9d4-0x28)/4]; ContextData* unk9D4; void FUN_0094E7A0(Input*,Value*); void FUN_00958090(RefObj**,Value*,int); bool SetVariableArray(int,const char*,unsigned,void*,unsigned,int); };
__forceinline void release(RefObj* r) { --r->refs; _ReadWriteBarrier(); if (!r->refs) r->FUN_009802B0(); }
struct ArrayPath { RefObj* ref; union { unsigned tmp; Input* input; }; };
struct ArrayValues { Value value, v, v2, v1, v5, v0, v4, v3; };
// FUNCTION: 0x0095A510
bool GFxMovieRoot::SetVariableArray(int type,const char* name,unsigned index,void* data,unsigned count,int mode) {
 ArrayPath path;
 ArrayValues f;
 if (!unk24) return false;
 unsigned old; _controlfp_s(&old,0,0); _controlfp_s(&path.tmp,0,0x30000);
 Context* context=unk24->f23(); path.ref=Intern(context->data,name); ++path.ref->refs;
 f.value.type=0; Object* obj;
 if (context->FUN_0093D7E0(&path.ref,&f.value,0,0,0,0) && f.value.type==6 && (obj=f.value.FUN_00983120(context)) && obj->objectIface.f2()==7) obj->iface->add(obj);
 else { Object* created; void* mem=GMemory::Alloc(0x48); if(mem) { ((int*)mem)[1]=0x56471e89; ((int*)mem)[2]=0x9fe1234a; GFxHolder* holder=(GFxHolder*)unk24->f23(); created=new(mem) GASArrayObject(holder); } else created=0; _ReadWriteBarrier(); obj=created; }
 if(index+count>obj->size) obj->FUN_009B67F0(index+count);

 switch(type) {
 case 0: for(unsigned i=0;i<count;i++) { int n=((int*)data)[i]; f.v0.type=4; f.v0.data.i=n; obj->FUN_009B6000(index+i,&f.v0.type); if(f.v0.type>=5) f.v0.FUN_00983360(); } break;
 case 2: for(unsigned i=0;i<count;i++) { f.v2.data.d=((float*)data)[i]; f.v2.type=3; obj->FUN_009B6000(index+i,&f.v2.type); if(f.v2.type>=5) f.v2.FUN_00983360(); } break;
 case 1: for(unsigned i=0;i<count;i++) { f.v1.data.d=((double*)data)[i]; f.v1.type=3; obj->FUN_009B6000(index+i,&f.v1.type); if(f.v1.type>=5) f.v1.FUN_00983360(); } break;
 case 5: { unsigned i=0; if(count>0) { path.input=(Input*)data; do { f.v5.type=0; FUN_0094E7A0(path.input,&f.v5); obj->FUN_009B6000(index+i,&f.v5.type); if(f.v5.type>=5) f.v5.FUN_00983360(); ++path.input; ++i; } while(i<count); } } break;
 case 3: for(unsigned i=0;i<count;i++) { ContextData* stringContext=unk9D4; _ReadWriteBarrier(); RefObj* r=Intern(stringContext,((const char**)data)[i]); ++r->refs; f.v3.type=5; f.v3.data.ref=r; ++r->refs; obj->FUN_009B6000(index+i,&f.v3.type); if(f.v3.type>=5) f.v3.FUN_00983360(); if(--r->refs==0) r->FUN_009802B0(); } break;
 case 4: for(unsigned i=0;i<count;i++) { ContextData* wideContext=unk9D4; const wchar_t* text=((const wchar_t**)data)[i]; RefObj* r=((FUN_009804B0Receiver*)((char*)wideContext+0x23c))->FUN_009804E0(text); ++r->refs; f.v4.type=5; f.v4.data.ref=r; ++r->refs; obj->FUN_009B6000(index+i,&f.v4.type); if(f.v4.type>=5) f.v4.FUN_00983360(); if(--r->refs==0) r->FUN_009802B0(); } break;
 }
 f.v.type=0; f.v.FUN_00984200(obj); bool result=unk24->f23()->FUN_0093DA90(&path.ref,&f.v,0,mode==0);
 if((!result && mode!=0)||mode==2) FUN_00958090(&path.ref,&f.v,mode);
 if(f.v.type>=5) f.v.FUN_00983360(); if(f.value.type>=5) f.value.FUN_00983360(); obj->iface->release(obj,0); release(path.ref); unsigned finalTmp; _controlfp_s(&finalTmp,old,0x30000); return result;
}





