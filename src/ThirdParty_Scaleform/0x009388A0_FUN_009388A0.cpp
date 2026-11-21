struct RefObj { int pad[3]; int refs; unsigned hash; void FUN_009802B0(); };
struct Value;
Value* __fastcall FUN_00982A50(Value*, void*, const Value*);
void __fastcall FUN_00983480(Value*, void*, const Value*);
struct Value { unsigned type; int pad[3]; void FUN_00983360();  };
struct Pair { RefObj* key; Value value; __forceinline void Copy(const Pair& p) { key=p.key; ++key->refs; ((void (__thiscall *)(Value*, const Value*))FUN_00982A50)(&value,&p.value); } };
struct Entry { int next; Pair pair; };
struct Table { unsigned count, mask; Entry entries[1]; };
struct Input { RefObj** key; Value* value; };
struct HashTable { Table* table; void FUN_00936650(unsigned); void FUN_009388A0(const Input*, unsigned); };
// Inserts an entry into the hash table, relocating an occupied bucket if necessary.
// FUNCTION: 0x009388A0
void HashTable::FUN_009388A0(const Input* input, volatile unsigned hash) {
 volatile int unused = 0;
 if (!table) FUN_00936650(8); else if (table->count * 5 > table->mask * 4 + 4) FUN_00936650(table->mask * 2 + 2);
 Table* __restrict t = table; unsigned index = hash; index &= t->mask;

 ++t->count;
 Entry* e = &table->entries[index];
 if (e->next == -2) {
  Pair temp; temp.key = *input->key; ++temp.key->refs;
  Value& value = temp.value; ((void (__thiscall *)(Value*, const Value*))FUN_00982A50)(&value, input->value);
  e->next = -1; e->pair.Copy(temp);
  if ((unsigned char)value.type >= 5) value.FUN_00983360();
  RefObj* key = temp.key; --key->refs; if (key->refs == 0) key->FUN_009802B0();
 } else {
  unsigned empty = index;
  do { empty = (empty + 1) & table->mask; } while (table->entries[empty].next != -2);
  Entry* dest = &table->entries[empty];
  int home = e->pair.key->hash; home &= table->mask;
  if (home == index) {
   if (dest) { dest->next=e->next; dest->pair.key=e->pair.key; ++dest->pair.key->refs; ((Value* (__thiscall *)(Value*, const Value*))FUN_00982A50)(&dest->pair.value,&e->pair.value); }
   RefObj* key=*input->key; ++key->refs; RefObj* old=e->pair.key; if (--old->refs==0) old->FUN_009802B0(); e->pair.key=key; ((void (__thiscall *)(Value*, const Value*))FUN_00983480)(&e->pair.value,input->value); e->next=empty;
  } else {
   Entry* prev=&table->entries[e->pair.key->hash & table->mask]; while (prev->next != index) prev=&table->entries[prev->next];
   if (dest) { dest->next=e->next; dest->pair.key=e->pair.key; ++dest->pair.key->refs; ((Value* (__thiscall *)(Value*, const Value*))FUN_00982A50)(&dest->pair.value,&e->pair.value); }
   prev->next=empty;
   RefObj* key=*input->key; ++key->refs; RefObj* old=e->pair.key; if (--old->refs==0) old->FUN_009802B0(); e->pair.key=key; ((void (__thiscall *)(Value*, const Value*))FUN_00983480)(&e->pair.value,input->value); e->next=-1;
  }
 }
}


