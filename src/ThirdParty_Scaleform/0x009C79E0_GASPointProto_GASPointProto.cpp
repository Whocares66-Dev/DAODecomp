#include "GASObjectInterface.h"
#include "GRefCountBaseImpl.h"
#include <string.h>
struct GASPointObject;
struct Entry { int pad[3]; int refs; void FUN_009802B0(); __forceinline void Release() { --refs; if (refs==0) FUN_009802B0(); } };
struct State { int data[3]; void FUN_00980BD0(void*, unsigned char); void FUN_00980BF0(); };
struct FUN_00982C80 { void Run(State*); };
struct GMemory { static void* __stdcall Alloc(unsigned); };
struct GASCFunctionObject { int unk0, unk4, unk8; GASCFunctionObject(int**,int,int*) throw(); };
struct TableEntry { const char* name; int* function; };
extern TableEntry DAT_00B53FC8[];
template<class T> struct GRefCountBase : GRefCountBaseImpl {};
struct GASObject : GRefCountBase<GASObject>, GASObjectInterface { virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual bool vf13(GASEnvironment*,char*,GASValue*); virtual void vf15(); void vfunction13(int**,Entry**,GASValue*,unsigned char*); };
template<class T,class U> struct GASPrototype : GASObject { GASPrototype(int**,int,int*) throw(); };
struct GASPointProto : GASPrototype<GASPointObject,GASEnvironment> { virtual ~GASPointProto(); GASPointProto(int**,int,int*) throw(); };
struct StringTable { Entry* FUN_00980310(const char*, int, unsigned); };
struct StringManager { int pad[0x22c/4]; StringTable table; };
__forceinline Entry* Intern(StringManager* manager, const char* name) { return manager->table.FUN_00980310(name,strlen(name),0); }
// FUNCTION: 0x009C79E0
GASPointProto::GASPointProto(int** context, int arg, int* value) throw() : GASPrototype<GASPointObject,GASEnvironment>(context,arg,value) {
 int i=0;
 while (DAT_00B53FC8[i].name) {
  unsigned char flags=6;
  GASCFunctionObject* obj=(GASCFunctionObject*)GMemory::Alloc(0x34);
  if (obj) { obj->unk4=0x56471e89; obj->unk8=0x9fe1234a; obj=new(obj) GASCFunctionObject(context,arg,DAT_00B53FC8[i].function); } else obj=0;
  State state; state.FUN_00980BD0(obj,0);
  GASValue v; ((FUN_00982C80*)&v)->Run(&state);
  Entry* entry=Intern((StringManager*)((char*)*context+0x10),DAT_00B53FC8[i].name);
  ++entry->refs;
  reinterpret_cast<GASObject*>((GASObjectInterface*)this)->vfunction13(context,&entry,&v,&flags);
  entry->Release();
  if (v.type>=5) v.FUN_00983360();
  state.FUN_00980BF0();
  ++i;
 }
 unsigned char flags=2;
 GASValue v; v.type=4; v.data0=0;
 Entry* entry=Intern((StringManager*)((char*)*context+0x10),"length");
 ++entry->refs;
 reinterpret_cast<GASObject*>((GASObjectInterface*)this)->vfunction13(context,&entry,&v,&flags);
 entry->Release();
 if (v.type>=5) v.FUN_00983360();
}
