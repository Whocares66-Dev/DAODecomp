extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct RefObj { char pad[12]; int refs; unsigned hash; void FUN_009802B0(); };
struct Entry { unsigned next; RefObj* obj; char value; };
struct Table { unsigned count, mask; Entry entries[1]; };
struct Input { RefObj** obj; char* value; };
struct Buffer { Table* table; void FUN_0097E1A0(unsigned); void FUN_0097EB00(Input*, unsigned); };
// Inserts an entry into the table, relocating an occupied bucket when needed.
// FUNCTION: 0x0097EB00
void Buffer::FUN_0097EB00(Input* input, unsigned hash) {
 volatile int zero = 0;
 Table* t = table;
 if (!t) FUN_0097E1A0(8);
 else if (t->count * 5 > ((volatile Table*)t)->mask * 4 + 4) FUN_0097E1A0(((volatile Table*)t)->mask * 2 + 2);
 t = table;
 unsigned index = *(volatile unsigned*)&hash; index &= t->mask;
 ++t->count;
 t = table;
 Entry* e = &t->entries[index];
 if (e->next == 0xfffffffe) {
  RefObj* obj = *input->obj; ++obj->refs;
  char value = *input->value;
  e->next = -1; e->obj = obj; ++obj->refs; e->value = value;
  if (!--obj->refs) obj->FUN_009802B0();
 } else {
  unsigned freeIndex = index;
  do { freeIndex = (freeIndex + 1) & t->mask; } while (t->entries[freeIndex].next != 0xfffffffe);
  Entry* freeEntry = &t->entries[freeIndex];
  unsigned home = e->obj->hash & t->mask;
  if (home == index) {
   if (freeEntry) { freeEntry->next = e->next; freeEntry->obj = e->obj; ++freeEntry->obj->refs; freeEntry->value = e->value; }
   RefObj* obj = *input->obj; ++obj->refs;
   RefObj* old = e->obj; if (!--old->refs) old->FUN_009802B0();
   e->obj = obj; e->value = *input->value; ((volatile Entry*)e)->next = freeIndex;
  } else {
   Entry* prev = &t->entries[home];
   while (prev->next != index) prev = &t->entries[prev->next];
   if (freeEntry) { freeEntry->next = e->next; freeEntry->obj = e->obj; ++freeEntry->obj->refs; freeEntry->value = e->value; }
   prev->next = freeIndex;
   RefObj* obj = *input->obj; ++obj->refs;
   RefObj* old = e->obj; if (!--old->refs) old->FUN_009802B0();
   e->obj = obj; e->value = *input->value; _ReadWriteBarrier(); e->next = -1;
  }
 }
}


