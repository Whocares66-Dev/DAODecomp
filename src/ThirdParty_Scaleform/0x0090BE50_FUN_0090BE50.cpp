#include <new>
class GLock { public: void Lock(); void Unlock(); char pad[20]; };
namespace GMemory { void* __stdcall Alloc(unsigned); }
struct KeyInterface { virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual unsigned Hash(unsigned); };
struct Key { KeyInterface* iface; unsigned value; };
struct Ref;
struct RefOps { void (__fastcall *add)(Ref*); };
struct Ref { int unk0; unsigned unk4; union { RefOps* ops; unsigned unk8; }; };
struct Pair { int state; Ref* slot; };
struct Table { int unk0; unsigned mask; };
struct HashTable { Table* table; void FUN_0090B500(const unsigned*, unsigned); int FUN_0090B250(Key*, int); void FUN_0090B410(Key*); };
int __fastcall FUN_0090B250(Table**, void*, Key*, int);
void __fastcall FUN_0090B410(Table**, void*, Key*);
bool __fastcall FUN_0090B7F0(long*);
struct PairHash { char unk0; int FUN_0090B1A0(Pair*) throw(); };
class GFxResourceLib { public:
 class ResourceSlot : public Ref { public: ResourceSlot(GFxResourceLib*, const Key&) throw(); };
 char pad[0x14]; GLock lock; HashTable hash;
 int FUN_0090BE50(Pair*, Key*);
};
// Looks up a resource slot or creates a new one.
// FUNCTION: 0x0090BE50
int GFxResourceLib::FUN_0090BE50(Pair* out, Key* key) {
 struct { char unk0, unk1; volatile char equalState; PairHash hasher; union { GFxResourceLib* lib; Pair pair; }; } local;
 GFxResourceLib* lib = this;
 local.lib = lib;
 lock.Lock();
 if (hash.table) {
  volatile char hashState = 0; local.equalState = 0;
  unsigned h = key->iface ? key->iface->Hash(key->value) : 0;
  unsigned index = hash.table->mask;
  index &= h;
  int i = hash.FUN_0090B250(key, index);
  if (i >= 0) {
   Pair* p = (Pair*)((char*)hash.table + (i+1)*16);
   if (p) {
    if (!p->state) {
     if (FUN_0090B7F0((long*)p->slot)) { out->slot = p->slot; out->state = 1; lock.Unlock(); return 1; }
     hash.FUN_0090B410(key);
    } else { out->slot = p->slot; out->state = 2; out->slot->ops->add(out->slot); int result = out->state; lock.Unlock(); return result; }
   }
   lib = local.lib;
  }
 }
 ResourceSlot* slot = (ResourceSlot*)GMemory::Alloc(100);
 if (slot) { slot->unk4 = 0x56471e89; slot->unk8 = 0x9fe1234a; slot = new(slot) ResourceSlot(lib, *key); }
 if (!slot) { lock.Unlock(); return 4; }
 local.pair.state = 1; local.pair.slot = slot;
 hash.FUN_0090B500((unsigned*)&local.pair, local.hasher.FUN_0090B1A0(&local.pair));
 out->slot = slot; out->state = 3; lock.Unlock(); return 3;
}
