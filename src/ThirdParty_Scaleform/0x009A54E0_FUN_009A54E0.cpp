namespace GMemory { void __stdcall Free(void*); }
struct Ref { int count; char flag; };
struct Item;
struct Ops { void (__thiscall *first)(Item*); void (__fastcall *second)(Item*, int); };
struct ObjectOps { void* slots[20]; bool (__thiscall *check)(void*, void*, void*, int); };
struct Object { ObjectOps* vtable; };
struct Item { char pad[8]; Ops* ops; int unkC; Object object; };
struct Entry { Ref* ref; Item* item; };
struct Table { Entry* entries; unsigned count; };
template<class T, class E> struct GASPrototype { char pad[0x4c]; Table* table; bool FUN_009A54E0(void*, GASPrototype*); };
struct GASBitmapData; struct GASEnvironment;
// Searches the prototype's entries for a matching object.
// FUNCTION: 0x009A54E0
bool GASPrototype<GASBitmapData,GASEnvironment>::FUN_009A54E0(void* a, GASPrototype* b) {
 if (this == b) return true;
 if (table) {
  unsigned n = table->count;
  for (unsigned i = 0; i < n; ++i) {
   Entry* e = &table->entries[i];
   if (e->item && !e->ref->flag) {
    Ref* ref = e->ref; if (ref && --ref->count == 0) GMemory::Free(ref);
    e->ref = 0; e->item = 0;
   }
   Item* p = e->item;
   if (p) {
    p->ops->first(p); p->ops->first(p); p->ops->second(p, 0);
    if (p->object.vtable->check(&p->object, a, b, 1)) { p->ops->second(p, 0); return true; }
    p->ops->second(p, 0);
   }
  }
 }
 return false;
}


