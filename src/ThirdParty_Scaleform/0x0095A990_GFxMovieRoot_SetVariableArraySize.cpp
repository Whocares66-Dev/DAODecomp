#include <intrin.h>
#include <new>
struct RefObj { int pad[3]; int refs; void FUN_009802B0(); };
struct FUN_009804B0Receiver { RefObj* FUN_009804B0(const char*); };
struct Context;
struct Object;
struct Value { unsigned char type; unsigned char pad1, pad2, pad3; int pad[3]; void FUN_00983360(); Object* FUN_00983120(Context*); };
struct GASValue { unsigned char type; unsigned char pad1, pad2, pad3; int pad[3]; void FUN_00983360(); void FUN_00984200(Object*); };
struct ObjectInterface { virtual void f0(); virtual void f1(); virtual int f2(); };
struct Object { int pad0[2]; struct Interface { void (__fastcall *add)(Object*); void (__fastcall *release)(Object*, int); } *iface; int padC; ObjectInterface objectIface; char pad14[0x24]; int size; void FUN_009B67F0(int); };
struct ContextData { char pad[0x23c]; FUN_009804B0Receiver receiver; };
struct Context { char pad[0x78]; ContextData* data; bool FUN_0093D7E0(RefObj**,Value*,int,int,int,int); bool FUN_0093DA90(RefObj**,GASValue*,int,bool); };
struct GFxHolder;
struct GASArrayObject : Object { GASArrayObject(GFxHolder*) throw(); };
struct Movie { virtual void f00(); virtual void f01(); virtual void f02(); virtual void f03(); virtual void f04(); virtual void f05(); virtual void f06(); virtual void f07(); virtual void f08(); virtual void f09(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual Context* f23(); };
namespace GMemory { void* __stdcall Alloc(unsigned); }
class GFxMovieRoot { public: char pad[0x24]; Movie* unk24; void FUN_00958090(RefObj**, GASValue*, int); bool SetVariableArraySize(const char*, int, int); };
__forceinline void release(RefObj* r) { int* count=&r->refs; --*count; _ReadWriteBarrier(); if (*count==0) r->FUN_009802B0(); }
// FUNCTION: 0x0095A990
bool GFxMovieRoot::SetVariableArraySize(const char* name, int size, int mode) {
 if (!unk24) return false;
 Context* context=unk24->f23();
 void* data=context->data; RefObj* ref=((FUN_009804B0Receiver*)((char*)data+0x23c))->FUN_009804B0(name); ++*(volatile int*)&ref->refs;
 Value value; value.type=0;
 if (context->FUN_0093D7E0(&ref,&value,0,0,0,0) && value.type==6) {
  Object* obj=value.FUN_00983120(context);
  if (obj && obj->objectIface.f2()==7) {
   obj->iface->add(obj);
   if (size!=obj->size) obj->FUN_009B67F0(size);
   if(value.type>=5) value.FUN_00983360();
   obj->iface->release(obj,0); release(ref); return true;
  }
 }
 void* mem=GMemory::Alloc(0x48);
 GASArrayObject* obj;
 if (mem) { ((int*)mem)[1]=0x56471e89; ((int*)mem)[2]=0x9fe1234a; GFxHolder* holder=(GFxHolder*)unk24->f23(); obj=new(mem) GASArrayObject(holder); } else obj=0;
 obj->FUN_009B67F0(size);
 GASValue v; v.type=0; v.FUN_00984200(obj);
 bool result=unk24->f23()->FUN_0093DA90(&ref,&v,0,mode==0);
 if ((!result && mode!=0) || mode==2) FUN_00958090(&ref,&v,mode);
 if(v.type>=5) v.FUN_00983360();
 if(value.type>=5) value.FUN_00983360();
 if(obj) obj->iface->release(obj,0);
 release(ref); return result;
}


