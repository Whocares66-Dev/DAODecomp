#include "GASObjectInterface.h"
#include "GRefCountBaseImpl.h"
#include <string.h>
struct GASStringContext;
struct GASFunctionRef;
struct GASObject;
struct GASFnCall;
typedef void (*NativeFunction)(const GASFnCall&);
struct Entry { int pad[3]; int refs; void FUN_009802B0(); __forceinline void Release() { --refs; if (refs==0) FUN_009802B0(); } };
struct GASCFunctionObject;
struct GASFunctionRef { int data[3]; void FUN_00980BD0(GASCFunctionObject*, unsigned char); void FUN_00980BF0(); };
struct FUN_00982C80 { void Run(GASFunctionRef*); };
struct GMemory { static void* __stdcall Alloc(unsigned); };
struct GASCFunctionObject { int unk0, unk4, unk8; GASCFunctionObject(GASStringContext*, GASObject*, NativeFunction) throw(); };
struct TableEntry { const char* name; NativeFunction function; };
extern TableEntry DAT_00B504D8[];
template<class T> struct GRefCountBase : GRefCountBaseImpl {};
struct GASObject : GRefCountBase<GASObject>, GASObjectInterface { virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual bool vf13(GASEnvironment*,char*,GASValue*); virtual void vf15(); void vfunction13(GASStringContext*,Entry**,GASValue*,unsigned char*); };
struct GASRectangleObject : GASObject {};
template<class T,class U> struct GASPrototype : T { GASPrototype(GASStringContext*, GASObject*, GASFunctionRef*) throw(); };
struct GASRectangleProto : GASPrototype<GASRectangleObject,GASEnvironment> { virtual ~GASRectangleProto(); GASRectangleProto(GASStringContext*, GASObject*, GASFunctionRef*) throw(); };
struct StringTable { Entry* FUN_00980310(const char*, int, unsigned); };
struct StringManager { int pad[0x22c/4]; StringTable table; };
__forceinline Entry* Intern(StringManager* manager, const char* name) { return manager->table.FUN_00980310(name,strlen(name),0); }
struct GASGlobalContext;
struct GASStringContext { GASGlobalContext* global; unsigned char version; };
// FUNCTION: 0x009A8470
GASRectangleProto::GASRectangleProto(GASStringContext* context, GASObject* prototype, GASFunctionRef* constructor) throw() : GASPrototype<GASRectangleObject,GASEnvironment>(context, prototype, constructor) {
 int i=0;
 while (DAT_00B504D8[i].name) {
  unsigned char flags=6;
  GASCFunctionObject* obj=(GASCFunctionObject*)GMemory::Alloc(0x34);
  if (obj) { obj->unk4=0x56471e89; obj->unk8=0x9fe1234a; obj=new(obj) GASCFunctionObject(context, prototype, DAT_00B504D8[i].function); } else obj=0;
  GASFunctionRef state; state.FUN_00980BD0(obj,0);
  GASValue v; ((FUN_00982C80*)&v)->Run(&state);
  Entry* entry=Intern((StringManager*)((char*)context->global+0x10),DAT_00B504D8[i].name);
  ++entry->refs;
  reinterpret_cast<GASObject*>((GASObjectInterface*)this)->vfunction13(context,&entry,&v,&flags);
  entry->Release();
  if (v.type>=5) v.FUN_00983360();
  state.FUN_00980BF0();
  ++i;
 }
 unsigned char flags0=2;
 GASValue v0; v0.type=4; v0.data0=0;
 Entry* entry0=Intern((StringManager*)((char*)context->global+0x10),"left");
 ++entry0->refs;
 reinterpret_cast<GASObject*>((GASObjectInterface*)this)->vfunction13(context,&entry0,&v0,&flags0);
 entry0->Release();
 if (v0.type>=5) v0.FUN_00983360();
 unsigned char flags1=2;
 GASValue v1; v1.type=4; v1.data0=0;
 Entry* entry1=Intern((StringManager*)((char*)context->global+0x10),"top");
 ++entry1->refs;
 reinterpret_cast<GASObject*>((GASObjectInterface*)this)->vfunction13(context,&entry1,&v1,&flags1);
 entry1->Release();
 if (v1.type>=5) v1.FUN_00983360();
 unsigned char flags2=2;
 GASValue v2; v2.type=4; v2.data0=0;
 Entry* entry2=Intern((StringManager*)((char*)context->global+0x10),"right");
 ++entry2->refs;
 reinterpret_cast<GASObject*>((GASObjectInterface*)this)->vfunction13(context,&entry2,&v2,&flags2);
 entry2->Release();
 if (v2.type>=5) v2.FUN_00983360();
 unsigned char flags3=2;
 GASValue v3; v3.type=4; v3.data0=0;
 Entry* entry3=Intern((StringManager*)((char*)context->global+0x10),"bottom");
 ++entry3->refs;
 reinterpret_cast<GASObject*>((GASObjectInterface*)this)->vfunction13(context,&entry3,&v3,&flags3);
 entry3->Release();
 if (v3.type>=5) v3.FUN_00983360();
 unsigned char flags4=2;
 GASValue v4; v4.type=4; v4.data0=0;
 Entry* entry4=Intern((StringManager*)((char*)context->global+0x10),"topLeft");
 ++entry4->refs;
 reinterpret_cast<GASObject*>((GASObjectInterface*)this)->vfunction13(context,&entry4,&v4,&flags4);
 entry4->Release();
 if (v4.type>=5) v4.FUN_00983360();
 unsigned char flags5=2;
 GASValue v5; v5.type=4; v5.data0=0;
 Entry* entry5=Intern((StringManager*)((char*)context->global+0x10),"bottomRight");
 ++entry5->refs;
 reinterpret_cast<GASObject*>((GASObjectInterface*)this)->vfunction13(context,&entry5,&v5,&flags5);
 entry5->Release();
 if (v5.type>=5) v5.FUN_00983360();
 unsigned char flags6=2;
 GASValue v6; v6.type=4; v6.data0=0;
 Entry* entry6=Intern((StringManager*)((char*)context->global+0x10),"size");
 ++entry6->refs;
 reinterpret_cast<GASObject*>((GASObjectInterface*)this)->vfunction13(context,&entry6,&v6,&flags6);
 entry6->Release();
 if (v6.type>=5) v6.FUN_00983360();
}
