#include <stddef.h>
__forceinline void* operator new(size_t, void* p) { return p; }
namespace GMemory { void* __stdcall Alloc(unsigned); }
struct RefThing;
struct RefOps { void (__thiscall *AddRef)(void*); void (__fastcall *Release)(void*, int); };
struct Ref { int a,b; RefOps* ops; };
struct Ptr { Ref* p; Ptr() {} ~Ptr() throw() { if(p) p->ops->Release(p,0); } operator int() const { return (int)p; } };
struct Lookup { Ptr* FUN_00939640(Ptr*, unsigned) throw(); };
class Unknown980BD0 { public: void FUN_00980BD0(int, unsigned char); };
class GASStageCtorFunction { public: static void operator delete(void*) throw() {} static void* operator new(size_t n) throw() { void* p=GMemory::Alloc(n); if(p) { ((volatile int*)p)[1]=0x56471e89; ((volatile int*)p)[2]=0x9fe1234a; } return p; } GASStageCtorFunction(int*, RefThing*) throw(); char pad[0x3c]; };
class GASStageProto { public: static void operator delete(void*) throw() {} static void* operator new(size_t n) throw() { void* p=GMemory::Alloc(n); if(p) { ((int*)p)[1]=0x56471e89; ((int*)p)[2]=0x9fe1234a; } return p; } GASStageProto(int*, int, int) throw(); char pad[0x4c]; };
class Value { public: unsigned char type; int pad[3]; void FUN_00983360(); };
class FUN_00982C80 { public: void* Run(int*); int pad[4]; };
struct Pair { int* key; GASStageProto** value; };
class GASGlobalContext { public: char pad0[0x58]; int unk58; char pad5c[0x214]; int unk270; char pad274[8]; RefThing* unk27c; char pad280[0x10]; void** unk290; void FUN_00928250(Pair*); };
struct Invoke { void (__thiscall *call)(void*, Value*, int*, void*, void*); };
// Creates the Stage constructor and prototype and registers them in the global context.
// FUNCTION: 0x009BE0C0
int FUN_009BE0C0(Unknown980BD0* arg, GASGlobalContext* context) {
 GASStageProto* tmp;
 int key;
 struct Frame { int local[2]; Pair pair; Value val; } f;
 GASGlobalContext* ctx=(GASGlobalContext* volatile&)context; f.local[0]=(int)ctx; *(unsigned char*)&f.local[1]=8;
 GASStageCtorFunction* ctor=(GASStageCtorFunction*)GMemory::Alloc(0x3c);
 if(ctor) { ((volatile int*)ctor)[1]=0x56471e89; ((volatile int*)ctor)[2]=0x9fe1234a; int* params=f.local; RefThing* ref=ctx->unk27c; ctor=::new(ctor) GASStageCtorFunction(params,ref); } else ctor=0;
 arg->FUN_00980BD0((int)ctor,0);
 GASStageProto* proto=new GASStageProto(f.local,(int)*((Lookup*)ctx)->FUN_00939640(&Ptr(),1),(int)arg);
 if(proto) ((Ref*)proto)->ops->AddRef(proto);
 tmp=proto; key=0x12; f.pair.key=&key; f.pair.value=&tmp;
 ((GASGlobalContext*)((char*)ctx+0x270))->FUN_00928250(&f.pair);
 if(tmp) ((Ref*)tmp)->ops->Release(tmp,0);
 void** base=ctx->unk290;
 *(volatile char*)&context=0;
 Invoke* v=(Invoke*)((char*)*(void* volatile*)((char*)base+0x10)+0x30);
 void** obj=(void**)((char*)base+0x10);
  v->call(obj,(Value*)f.local,&ctx->unk58,((FUN_00982C80*)&f.val)->Run((int*)arg),&context);
 if(f.val.type>=5) f.val.FUN_00983360();
 if(proto) ((Ref*)proto)->ops->Release(proto,0);
 return (int)arg;
}




