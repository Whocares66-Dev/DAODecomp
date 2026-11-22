#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct Log;
struct RefThing { char pad[8]; void** table; int* FUN_00419080(); };
struct Entry { int* ref; RefThing* object; };
struct ArrayData { Entry* entries; int a,b; void FUN_00924580(unsigned); };
struct Value { union { unsigned char type; int word; }; int a,b,c; RefThing* FUN_00983120(Log*); void FUN_00983360(); };
struct GASArrayObject; struct GASEnvironment;
struct GASObject { int pad[4]; char interface[sizeof(GASObjectInterface)]; __forceinline bool lookup(int** p, int* name, Value* v) { return reinterpret_cast<GASObjectInterface*>(interface)->vf13(reinterpret_cast<GASEnvironment*>(p), reinterpret_cast<char*>(name), reinterpret_cast<GASValue*>(v)); } };

template<class T, class U> struct GASPrototype { char pad[0x50]; ArrayData* data; void FUN_009B8CF0(int**, unsigned, GASObject*); };
// Initializes array data or updates an entry from a resolved value.
// FUNCTION: 0x009B8CF0
void GASPrototype<GASArrayObject,GASEnvironment>::FUN_009B8CF0(int** p, unsigned count, GASObject* context) {
 if (!data && !context) { ArrayData* a = (ArrayData*)GMemory::Alloc(12); if (a) { a->entries=0; a->a=0; a->b=0; a->FUN_00924580(count); } else a=0; data=a; return; }
 Value v; v.type=0;
 typedef bool (__thiscall *Lookup)(void*, int**, int*, Value*);
 if (context->lookup(p,*p+0x47,&v)) {
  RefThing* obj=v.FUN_00983120(0);
  if (obj) ((void (__thiscall *)(RefThing*))obj->table[0])(obj);
  Entry* e=&data->entries[count]; e->object=obj;
  if (obj) { int* ref=obj->FUN_00419080(); int* old=e->ref; if (old && !--*old) GMemory::Free(old); e->ref=ref; }
  else { int* old=e->ref; if (old && !--*old) GMemory::Free(old); e->ref=0; }
  if(obj) ((void (__fastcall *)(RefThing*, int))obj->table[1])(obj,0);
 }
 if (v.type>=5) v.FUN_00983360();
}


