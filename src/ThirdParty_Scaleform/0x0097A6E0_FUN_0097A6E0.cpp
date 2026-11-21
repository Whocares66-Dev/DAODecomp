struct Key { unsigned a,b,c;
 __forceinline Key& operator=(const Key& k) { a=k.a; b=k.b; c=k.c; return *this; }
};
__forceinline unsigned GetHash(const Key& k) { return (k.a >> 6) ^ k.c ^ k.a; }
struct Pair { Key* key; unsigned* value; };
struct Entry { unsigned next; Key key; unsigned value; };
struct Table { unsigned count, mask; Entry entries[1]; };
struct Holder {
 Table* table;
 void FUN_00979750(unsigned);
 void FUN_0097A6E0(Pair*, volatile unsigned);
};
// Inserts a key and value into the hash table, relocating a collision if needed.
// FUNCTION: 0x0097A6E0
void Holder::FUN_0097A6E0(Pair* pair, volatile unsigned hash) {
 if (!table) FUN_00979750(8);
 else if (table->count * 5 > table->mask * 4 + 4) FUN_00979750(table->mask * 2 + 2);
 Table* current = table;
 unsigned index = hash;
 index &= current->mask;
 ++current->count;
 Table* t = table;
 Entry* e = &t->entries[index];
 if (e->next == 0xfffffffe) {
  Key key = *pair->key;
  unsigned value = *pair->value;
  *(volatile unsigned*)&e->next = 0xffffffff;
  *(volatile unsigned*)&e->key.a = key.a;
  *(volatile unsigned*)&e->key.b = key.b;
  e->key.c = key.c;
  e->value = value;
  return;
 }
 unsigned freeIndex = index;
 do { freeIndex = (freeIndex + 1) & t->mask; } while (t->entries[freeIndex].next != 0xfffffffe);
 Entry* freeEntry = &t->entries[freeIndex];
 unsigned h = GetHash(e->key) & t->mask;
 if (h == index) {
  if (freeEntry != 0) { freeEntry->next=e->next; freeEntry->key=e->key; freeEntry->value=e->value; }
  e->key = *pair->key;
  e->value = *pair->value;
  *(volatile unsigned*)&e->next = freeIndex;
 } else {
  h = GetHash(e->key) & t->mask;
  Entry* prev = &t->entries[h];
  while (prev->next != index) prev = &t->entries[prev->next];
  if (freeEntry) *freeEntry = *e;
  prev->next = freeIndex;
  e->key = *pair->key;
  e->value = *pair->value;
  *(volatile unsigned*)&e->next = 0xffffffff;
 }
}

