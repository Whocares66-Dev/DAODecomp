#include <new>
#include <windows.h>
// VC8's SDK and CRT use different signatures for these two intrinsics.
#define _interlockedbittestandset crt_interlockedbittestandset
#define _interlockedbittestandreset crt_interlockedbittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset

// Keep the full library declaration distinct from the slot header's outer class.
#define GFxResourceLib FullResourceLib
#define GRefCountBase FullResourceRefCountBase
#define GRefCountBaseImpl FullResourceRefCountBaseImpl
#include "GFxResourceLib.h"
#undef GRefCountBaseImpl
#undef GRefCountBase
#undef GFxResourceLib
#include "GFxResourceLib/ResourceSlot.h"

struct KeyInterface { virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual unsigned Hash(unsigned); };
struct Pair { int state; Ref* slot; };
struct Table { int unk0; unsigned mask; };
struct HashTable { Table* table; void FUN_0090B500(const unsigned*, unsigned); int FUN_0090B250(Key*, int); };
bool __fastcall FUN_0090B7F0(long*);
struct PairHash { char unk0; int FUN_0090B1A0(Pair*) throw(); };
struct ResourceLookup : ResourceLibData { int FUN_0090BE50(Pair*, Key*); };
// Looks up a resource slot or creates a new one.
// FUNCTION: 0x0090BE50
int ResourceLookup::FUN_0090BE50(Pair* out, Key* key) {
 struct { char unk0, unk1; volatile char equalState; PairHash hasher; union { ResourceLookup* lib; Pair pair; }; } local;
 ResourceLookup* lib = this;
 local.lib = lib;
 lock.Lock();
 if (reinterpret_cast<HashTable&>(map).table) {
  volatile char hashState = 0; local.equalState = 0;
  unsigned h = key->object ? ((KeyInterface*)key->object)->Hash((unsigned)key->value) : 0;
  unsigned index = reinterpret_cast<HashTable&>(map).table->mask;
  index &= h;
  int i = reinterpret_cast<HashTable&>(map).FUN_0090B250(key, index);
  if (i >= 0) {
   Pair* p = (Pair*)((char*)reinterpret_cast<HashTable&>(map).table + (i+1)*16);
   if (p) {
    if (!p->state) {
     if (FUN_0090B7F0((long*)p->slot)) { out->slot = p->slot; out->state = 1; lock.Unlock(); return 1; }
     map.FUN_0090B410(reinterpret_cast<ResourceKey**>(key));
    } else { out->slot = p->slot; out->state = 2; out->slot->ops->add(out->slot); int result = out->state; lock.Unlock(); return result; }
   }
   lib = local.lib;
  }
 }
 typedef GFxResourceLib::ResourceSlot ResourceSlot;
 ResourceSlot* slot = (ResourceSlot*)GMemory::Alloc(100);
 if (slot) { slot->unk4 = 0x56471e89; slot->unk8 = 0x9fe1234a; slot = new(slot) ResourceSlot((Ref*)lib, *key); }
 if (!slot) { lock.Unlock(); return 4; }
 local.pair.state = 1; local.pair.slot = (Ref*)slot;
 reinterpret_cast<HashTable&>(map).FUN_0090B500((unsigned*)&local.pair, local.hasher.FUN_0090B1A0(&local.pair));
 out->slot = (Ref*)slot; out->state = 3; lock.Unlock(); return 3;
}
