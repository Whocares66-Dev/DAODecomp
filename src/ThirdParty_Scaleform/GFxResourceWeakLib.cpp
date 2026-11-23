#include "../../include/GFxResourceWeakLib.h"

namespace GMemory {
void __stdcall Free(void*);
}

struct Entry { int key; int unk4; int unk8; Resource* value; };

struct Table { int unk0; unsigned size; Entry entries[1]; };

struct Iterator {
 Table** table; unsigned index;
 __forceinline Iterator(Table** t, unsigned i) : table(t), index(i) {}
 static __forceinline Iterator begin(Table** t) {
  Table* data=*t;
  if (!data) return Iterator((Table**)data,0);
  unsigned n=data->size; unsigned i=0; Entry* p=data->entries;
  do { if(p->key != -2) break; ++i; ++p; } while(i<=n);
  return Iterator(t,i);
 }
 __forceinline bool valid() { return table && *table && index <= (*table)->size; }
 __forceinline void next() { Table* t = *table; unsigned n = t->size; if (index <= n) { ++index; while (index <= n && t->entries[index].key == -2) ++index; } }
};

__forceinline void clearRefs(Iterator it) { while (it.valid()) { it.table[0]->entries[it.index].value->unk8 = 0; it.next(); } }

struct HashEntry { unsigned next; GFxResource* key; };

struct HashData { unsigned unk0, unk4; HashEntry entries[1]; };

class HashSet { public: HashData* data; unsigned FindIndex(GFxResource* const*, unsigned) const; void FUN_0090B620(GFxResource* const*, unsigned); void FUN_0090B900(unsigned); __forceinline GFxResource** Get(GFxResource* const&) const; };



struct ResourceData { char pad0[0x14]; HashSet set; };

unsigned HashSet::FindIndex(GFxResource* const* key, unsigned hash) const {
 const HashData* t = data;
 const HashEntry* e = &t->entries[hash];
 unsigned idx = hash;
 if (e->next != 0xFFFFFFFE && (((unsigned)e->key >> 6 ^ (unsigned)e->key) & t->unk4) == hash) {
  for (;;) {
   unsigned k = (unsigned)e->key;
   if (((k >> 6 ^ k) & t->unk4) == hash && k == (unsigned)*key) return idx;
   idx = e->next;
   if (idx == 0xFFFFFFFF) break;
   e = &t->entries[idx];
  }
 }
 return 0xFFFFFFFF;
}

void HashSet::FUN_0090B620(GFxResource* const* key, unsigned hash) {
 if (!data) FUN_0090B900(8);
 else if (data->unk0 * 5 > (data->unk4 + 1) * 4) FUN_0090B900((data->unk4 + 1) * 2);
 HashData* t = data;
 unsigned i = hash & t->unk4;
 ++t->unk0;
 t = data;
 if (t->entries[i].next == 0xFFFFFFFE) {
  t->entries[i].next = 0xFFFFFFFF;
  t->entries[i].key = *key;
  return;
 }
 unsigned mask = t->unk4;
 unsigned freeIndex = i;
 do { freeIndex = (freeIndex + 1) & mask; } while (t->entries[freeIndex].next != 0xFFFFFFFE);
 unsigned v = (unsigned)t->entries[i].key;
 unsigned home = ((v >> 6) ^ v) & mask;
 HashEntry* freeEntry = &t->entries[freeIndex];
 if (home == i) {
  if (freeEntry) *freeEntry = t->entries[i];
  t->entries[i].key = *key;
  t->entries[i].next = freeIndex;
 } else {
  HashEntry* prev = &t->entries[home];
  while (prev->next != i) prev = &t->entries[prev->next];
  if (freeEntry) *freeEntry = t->entries[i];
  prev->next = freeIndex;
  t->entries[i].key = *key;
  t->entries[i].next = 0xFFFFFFFF;
 }
}

__forceinline GFxResource** HashSet::Get(GFxResource* const& key) const {
 HashData* d = data;
 if (!d) return 0;
 unsigned hash = (unsigned)key; hash >>= 6; hash ^= (unsigned)key; hash &= d->unk4;
 int i = FindIndex(&key, hash);
 if (i < 0) return 0;
 return &d->entries[i].key;
}

struct LookupEntry { int a; Resource* resource; int c,d; };

struct LookupTable { int a; unsigned mask; char pad[8]; LookupEntry entries[1]; };



__forceinline LookupEntry* Find(TableHolder* h, Key* p) {
 if (h->table) {
  unsigned hash = p->iface ? p->iface->Hash(p->value) : 0;
  unsigned mask = h->table->mask; mask &= hash; int index = h->FUN_0090B250(p, mask);
  if (index >= 0) return &h->table->entries[index];
 }
 return 0;
}

// From src/ThirdParty_Scaleform/0x0090BD30_FUN_0090BD30.cpp
// FUNCTION: 0x0090BD30
GFxResourceWeakLib::GFxResourceWeakLib(int param) throw() : GFxResourceLibBase(), lock(0) {
    unk28 = 0;
    SetRefCountModeNoThrow(this, 1);
    unk10 = param;
}

// From src/ThirdParty_Scaleform/0x0090BD70_FUN_0090BD70.cpp
// FUNCTION: 0x0090BD70
GFxResourceWeakLib::~GFxResourceWeakLib() throw() {
 lock.Lock();
 clearRefs(Iterator::begin(&table));
 lock.Unlock();
 if (table) {
  unsigned size=table->size;
  for(unsigned i=0;i<=size;++i) { if(table->entries[i].key != -2) table->entries[i].key=-2; }
  GMemory::Free(table); table = 0;
 }
}

// From src/ThirdParty_Scaleform/0x0090BFB0_FUN_0090BFB0.cpp
// FUNCTION: 0x0090BFB0
void GFxResourceWeakLib::FUN_0090BFB0(GFxResource* key) {
    lock.Lock();
    if (resourceData) {
        HashSet* set = &resourceData->set;
        if (!set->Get(key)) {
            set->FUN_0090B620(&key, ((unsigned)key >> 6) ^ (unsigned)key);
            key->AddRef();
        }
    }
    lock.Unlock();
}

// From src/ThirdParty_Scaleform/0x0090C030_FUN_0090C030.cpp
// FUNCTION: 0x0090C030
void GFxResourceWeakLib::FUN_0090C030(GFxResource* res)
{
    lock.Lock();
    if (target != 0) {
        target->lock.FUN_0090B720(&res);
        res->Release();
    }
    lock.Unlock();
}

// From src/ThirdParty_Scaleform/0x0090C100_FUN_0090C100.cpp
// FUNCTION: 0x0090C100
void GFxResourceWeakLib::FUN_0090C100(Resource* resource) {
 lock.Lock();
 Key key;
 Key* p = resource->GetKey(&key);
 LookupEntry* entry = Find(&holder, p);
 if (key.iface) key.iface->Release(key.value);
 if (entry && !entry->a && entry->resource == resource) {
  p = resource->GetKey(&key);
  holder.FUN_0090B410(p);
  if (key.iface) key.iface->Release(key.value);
 }
 lock.Unlock();
}
