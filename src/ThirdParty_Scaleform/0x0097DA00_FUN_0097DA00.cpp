#include <intrin.h>
struct RefObj { char pad[12]; int refs; unsigned hash; void FUN_009802B0(); };
struct Value { RefObj* obj; char flag; };
struct Entry { unsigned next; RefObj* obj; char flag; };
struct Table { unsigned count, mask; Entry entries[1]; };
struct Buffer { Table* table; void FUN_0097E300(); void FUN_0097DA00(const Value&, unsigned); };
// Inserts a value into the hash table, relocating an occupied entry when needed.
// FUNCTION: 0x0097DA00
void Buffer::FUN_0097DA00(const Value& value, unsigned hash) {
 FUN_0097E300();
 Table* first = table;
 _ReadWriteBarrier();
 unsigned index = (volatile unsigned&)hash; index &= first->mask;
 ++first->count;
 Table* t = table;
 Entry* entry = &t->entries[index];
 _ReadWriteBarrier();
 unsigned next = entry->next;
 _ReadWriteBarrier();
 unsigned empty = 0xfffffffe;
 if (next == empty) {
  entry->next = 0xffffffff;
  entry->obj = value.obj;
  ++entry->obj->refs;
  entry->flag = value.flag;
  return;
 }
 unsigned mask = t->mask;
 unsigned freeIndex = index;
 do { freeIndex = (freeIndex + 1) & mask; } while (t->entries[freeIndex].next != empty);
 Entry* freeEntry = &t->entries[freeIndex];
 unsigned home = entry->obj->hash & mask;
 if (home == index) {
  if (freeEntry) { freeEntry->next = entry->next; freeEntry->obj = entry->obj; ++freeEntry->obj->refs; char flag = entry->flag; _ReadWriteBarrier(); freeEntry->flag = flag; }
  RefObj* obj = value.obj; ++obj->refs;
  RefObj* old = entry->obj; if (--old->refs == 0) old->FUN_009802B0();
  entry->obj = obj; entry->flag = value.flag; _ReadWriteBarrier(); entry->next = freeIndex;
 } else {
  Entry* prev = &t->entries[home];
  while (prev->next != index) prev = &t->entries[prev->next];
  if (freeEntry) { freeEntry->next = entry->next; freeEntry->obj = entry->obj; ++freeEntry->obj->refs; char flag = entry->flag; _ReadWriteBarrier(); freeEntry->flag = flag; }
  prev->next = freeIndex;
  RefObj* obj = value.obj; ++obj->refs;
  RefObj* old = entry->obj; if (--old->refs == 0) old->FUN_009802B0();
  entry->obj = obj; entry->flag = value.flag; (volatile unsigned&)entry->next = 0xffffffff;
 }
}


