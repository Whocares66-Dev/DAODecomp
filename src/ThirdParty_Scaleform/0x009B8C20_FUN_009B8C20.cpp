namespace GMemory { void __stdcall Free(void*); }
struct GASArrayObject;
struct GASEnvironment;
struct GASNode;
struct GASNodeVTable { void (__thiscall *acquire)(GASNode*); void (__fastcall *release)(GASNode*, int); };
struct GASNodeObject;
struct GASNodeObjectVTable { void* slots[20]; bool (__thiscall *visit)(GASNodeObject*, void*, void*, int); };
struct GASNodeObject { GASNodeObjectVTable* vtable; };
struct GASNode { int unk0, unk4; GASNodeVTable* vtable; int unkC; GASNodeObject object; };
struct GASKey { int refs; char flag; };
struct GASEntry { GASKey* key; GASNode* value; };
struct GASList { GASEntry* entries; unsigned count; };
template<class T, class E> class GASPrototype { public: char pad0[0x60]; GASList* list; bool FUN_009B8C20(void*, GASPrototype*); };
// Searches the prototype's entries for a matching object.
// FUNCTION: 0x009B8C20
bool GASPrototype<GASArrayObject, GASEnvironment>::FUN_009B8C20(void* arg, GASPrototype* other) {
 if (this == other) return true;
 if (list) {
  unsigned count = list->count;
  for (unsigned i = 0; i < count; ++i) {
   GASEntry* entry = &list->entries[i];
   if (entry->value && !entry->key->flag) {
    GASKey* key = entry->key; if (key && --key->refs == 0) GMemory::Free(key);
    entry->key = 0; entry->value = 0;
   }
   GASNode* node = entry->value;
   if (node) {
    node->vtable->acquire(node); node->vtable->acquire(node); node->vtable->release(node, 0);
    if (node->object.vtable->visit(&node->object, arg, other, 1)) { node->vtable->release(node, 0); return true; }
    node->vtable->release(node, 0);
   }
  }
 }
 return false;
}

