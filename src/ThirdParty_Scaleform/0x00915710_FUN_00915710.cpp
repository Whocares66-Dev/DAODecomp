class GLock { public: void Lock(); void Unlock(); };
struct State; struct RefOps { void (__thiscall *AddRef)(State*); };
struct State { char pad[8]; RefOps* ops; };
struct Entry { State* state; int unk4, unk8; };
struct TableData { int unk0; int mask; int unk8, unkC; Entry entries[1]; };
class HashTable { public: TableData* data; int Find(const int*, int); };
class GFxSharedStateImpl;
class StateInterface { public: virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void Get(State**, const int*, unsigned); };
struct Parent { char pad[16]; StateInterface iface; };
class GFxSharedStateImpl { public: char pad[12]; Parent* parent; HashTable table; GLock lock; void FUN_00915710(State**, const int*, unsigned); };
// Fills missing states from the table and forwards unresolved entries to the parent.
// FUNCTION: 0x00915710
void GFxSharedStateImpl::FUN_00915710(State** out, const int* keys, unsigned count) {
 bool missing = false;
 lock.Lock();
 for (unsigned i = 0; i < count; ++i) {
  if (!out[i]) {
   TableData* data = table.data;
   int index;
   Entry* entry;
   if (!data || (index = table.Find(&keys[i], data->mask & keys[i])) < 0 || !(entry = &data->entries[index])) missing = true;
   else { entry->state->ops->AddRef(entry->state); out[i] = entry->state; }
  }
 }
 lock.Unlock();
 if (missing) { Parent* p = parent; if (p) p->iface.Get(out, keys, count); }
}

