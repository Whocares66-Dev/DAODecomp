extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include <windows.h>
struct RCNode { int unk0, unk4; volatile LONG refCount; };
struct RCPtr { RCNode* p; void Assign(const RCPtr&); };
struct HashObject { unsigned next, key; RCPtr value; __forceinline HashObject(const HashObject& o) : next(o.next), key(o.key), value(o.value) { InterlockedExchangeAdd(&value.p->refCount, 1); } unsigned FUN_00961670(unsigned); };
inline void* operator new(unsigned, void* p) { return p; }
struct Data { unsigned count, mask; HashObject entries[1]; };
struct Table { Data* data; void FUN_00919370(unsigned); void FUN_0091A2D0(const unsigned*, unsigned); };

unsigned HashObject::FUN_00961670(unsigned mask) { unsigned count=4, result=0x1505; do { result *= 0x1003f; --count; result += *((unsigned char*)this + count + 4); } while(count>0); return result & mask; }
// Inserts an entry into the hash table, relocating an existing entry when necessary.
// FUNCTION: 0x0091A2D0
void Table::FUN_0091A2D0(const unsigned* key, unsigned hash) {
 if (!data) FUN_00919370(8);
 else if (data->count * 5 > data->mask * 4 + 4) FUN_00919370(data->mask * 2 + 2);
 Data* current = data;
 unsigned index = (volatile unsigned&)hash;
 index &= current->mask;
 _ReadWriteBarrier();
 ++current->count;
 Data* d = data;
 HashObject* entry = &d->entries[index];
 if (entry->next == (unsigned)-2) {
  entry->next = -1; entry->key = key[0]; entry->value.p = *(RCNode**)(key + 1);
  InterlockedExchangeAdd(&entry->value.p->refCount, 1);
  return;
 }
 unsigned freeIndex = index;
 do { freeIndex = (freeIndex + 1) & d->mask; } while (d->entries[freeIndex].next != (unsigned)-2);
 HashObject* freeEntry = &d->entries[freeIndex];
 unsigned n = 4, h = 0x1505;
 do { h *= 0x1003f; --n; h += *((unsigned char*)entry + n + 4); } while (n > 0);
 n = d->mask; h &= n; if (h == index) {
  if (freeEntry) new (freeEntry) HashObject(*entry);
  entry->key = key[0]; entry->value.Assign(*(RCPtr*)(key + 1)); entry->next = freeIndex;
 } else {
  unsigned home = entry->FUN_00961670(n);
  HashObject* prev = &d->entries[home];
  while (prev->next != index) prev = &d->entries[prev->next];
  if (freeEntry) new (freeEntry) HashObject(*entry);
  prev->next = freeIndex;
  entry->key = key[0]; entry->value.Assign(*(RCPtr*)(key + 1)); entry->next = -1;
 }
}



