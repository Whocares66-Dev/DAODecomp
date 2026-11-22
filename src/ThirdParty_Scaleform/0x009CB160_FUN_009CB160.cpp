#include <stddef.h>
struct Obj; struct Ops { void (__thiscall *add)(Obj*); void (__fastcall *release)(Obj*, int); }; struct Obj { int pad[2]; Ops* ops; };
struct Ptr { Obj* p; };
struct AutoPtr { Obj* p; AutoPtr() {} ~AutoPtr() throw() { if(p) p->ops->release(p,0); } };
struct Ctx { void* p; unsigned char type; };
namespace GMemory { void* __stdcall Alloc(unsigned); }
inline void* operator new(size_t, void* p) { return p; }
class GASImeCtorFunction { public: int pad[13]; GASImeCtorFunction(Ctx*) throw(); };
class GASImeProto { public: int pad[19]; GASImeProto(int*, int, int) throw(); };
struct Unknown980BD0 { void FUN_00980BD0(int, unsigned char); };
Ptr* __fastcall FUN_00939640(void*, void*, Ptr*, unsigned);
struct Table { void FUN_00928250(void*); };
struct FUN_00982C80 { int pad[4]; void* Run(int*); };
struct Value { unsigned char type; int a,b,c; void FUN_00983360(); };
struct Manager { char pad[16]; void* vtable; };
struct GASGlobalContext { Ptr* FUN_00939640(const AutoPtr&,unsigned) throw(); char pad[0x68]; int unk68; char pad6c[0x204]; Table table; char pad274[0x10]; Manager* manager; };
struct Pair { int* key; Ptr* value; };

__forceinline GASImeProto* BuildProto(GASImeProto* p, int* ctx, int parent, int result) { return new(p) GASImeProto(ctx,parent,result); }
// Creates and registers the IME constructor and prototype.
// FUNCTION: 0x009CB160
Unknown980BD0* FUN_009CB160(Unknown980BD0* result, GASGlobalContext* context) {
 int key; Ptr p;  union { Value v; struct { Ctx ctx; Pair pair; } data; } u; *(void* volatile*)&u.data.ctx.p=context; u.data.ctx.type=8;
 GASImeCtorFunction* ctor=(GASImeCtorFunction*)GMemory::Alloc(0x34);
 if(ctor) { ctor->pad[1]=0x56471e89; ctor->pad[2]=0x9fe1234a; ctor=new(ctor) GASImeCtorFunction(&u.data.ctx); } else ctor=0;
 result->FUN_00980BD0((int)ctor,0);
 GASImeProto* proto=(GASImeProto*)GMemory::Alloc(0x4c);
 proto=proto ? (proto->pad[1]=0x56471e89, proto->pad[2]=0x9fe1234a, BuildProto(proto,(int*)&u.data.ctx,(int)context->FUN_00939640(AutoPtr(),1)->p,(int)result)) : 0;
 if(proto) ((Obj*)proto)->ops->add((Obj*)proto);
 p.p=(Obj*)proto; key=0x16; u.data.pair.key=&key; u.data.pair.value=&p; context->table.FUN_00928250(&u.data.pair);
 if(p.p) p.p->ops->release(p.p,0);
 char flag=0; FUN_00982C80 temp;
 typedef void (__thiscall *Call)(void*,Value*,int*,void*,char*);
 GASGlobalContext* saved=context;
 void* vt=saved->manager->vtable;
 call_again:
 ((Call)*(void**)((char*)vt+0x30))(&saved->manager->vtable,&u.v,&saved->unk68,temp.Run((int*)result),&flag);
 if(((Value*)&temp)->type>=5) ((Value*)&temp)->FUN_00983360();
 if(proto) ((Obj*)proto)->ops->release((Obj*)proto,0);
 return result;
}





