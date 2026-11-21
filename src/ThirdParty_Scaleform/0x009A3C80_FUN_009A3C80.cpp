class GMemory { public: static void __stdcall Free(void*); };
struct Key { int refs; char flag; };
struct Item;
struct Ops { void (__fastcall *a)(Item*); void (__fastcall *b)(Item*, int); };
struct Sub;
struct SubOps { void* pad[20]; bool (__thiscall *f)(Sub*, void*, void*, int); };
struct Sub { SubOps* ops; };
struct Item { int pad[2]; Ops* ops; int unkC; Sub sub; };
struct Entry { Key* key; Item* value; };
struct Array { Entry* entries; unsigned size; };
struct GASTextFormatObject; struct GASEnvironment;
template<class T, class U> class GASPrototype { public: char pad[0xa0]; Array* array; bool FUN_009A3C80(void*, GASPrototype*); };
// Searches prototype entries for a matching value.
// FUNCTION: 0x009A3C80
template<class T, class U> bool GASPrototype<T,U>::FUN_009A3C80(void* a, GASPrototype* b) {
 if (this == b) return true;
 if (array) {
  unsigned count = array->size;
  for (unsigned i=0; i<count; ++i) {
   Entry* e = &array->entries[i];
   if (e->value && !e->key->flag) {
    Key* k = e->key; if (k && --k->refs == 0) GMemory::Free(k);
    e->key = 0; e->value = 0;
   }
   Item* p = e->value;
   if (p) {
    p->ops->a(p); p->ops->a(p); p->ops->b(p,0);
    bool result = p->sub.ops->f(&p->sub,a,b,1);
    if (result) { p->ops->b(p,0); return true; }
    p->ops->b(p,0);
   }
  }
 }
 return false;
}
template class GASPrototype<GASTextFormatObject,GASEnvironment>;

