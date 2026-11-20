class GLock { public: void Lock(); void Unlock(); };
class GRefCountBaseImpl { public: void AddRef(); };
class GFxResource : public GRefCountBaseImpl {};
struct HashEntry { unsigned next; GFxResource* key; };
struct HashData { unsigned unk0, unk4; HashEntry entries[1]; };
class HashSet { public: HashData* data; unsigned FindIndex(GFxResource* const*, unsigned) const; void FUN_0090B620(GFxResource* const*, unsigned); void FUN_0090B900(unsigned); __forceinline GFxResource** Get(GFxResource* const&) const; };
struct GFxResourceWeakLibData { char pad0[0x10]; struct ResourceData* unk10; GLock lock; };
struct ResourceData { char pad0[0x14]; HashSet set; };
class GFxResourceWeakLib { public: GFxResourceWeakLibData data; void FUN_0090BFB0(GFxResource*); };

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

// Adds a resource to the locked weak resource set if it is absent.
// FUNCTION: 0x0090BFB0
void GFxResourceWeakLib::FUN_0090BFB0(GFxResource* key) {
    data.lock.Lock();
    if (data.unk10) {
        HashSet* set = &data.unk10->set;
        if (!set->Get(key)) {
            set->FUN_0090B620(&key, ((unsigned)key >> 6) ^ (unsigned)key);
            key->AddRef();
        }
    }
    data.lock.Unlock();
}





