struct RefObj { int unk0, unk4, unk8; int refs; unsigned hash; void FUN_009802B0(); };
struct GASValue { int unk0, unk4, unk8; void FUN_00980E00(const GASValue*, unsigned char); };
struct Value { unsigned type; int unk4, unk8, unkC; void FUN_00983360(); Value* FUN_00982A50(const Value*); };
struct State { int unk0, unk4, unk8; };
struct Other { RefObj** ref; GASValue* value; };
__forceinline void copyParts(GASValue* dst, const GASValue* src) {
 dst->FUN_00980E00(src, 0);
 ((Value*)(dst + 1))->FUN_00982A50((const Value*)(src + 1));
}
struct Holder { RefObj* ref; GASValue value; Value extra; void FUN_0099B710(Other*); Holder() {} Holder(const Holder& src) : ref(src.ref) { ++ref->refs; copyParts(&value, &src.value); } };
struct Object { int next; Holder holder; Object* FUN_0099B830(const Object&); Object(int n, const Holder& src):next(n),holder(src) {} };
struct Table { unsigned count, mask; Object entries[1]; };
struct HashTable { Table* table; void FUN_0099BFB0(unsigned); void FUN_0099CA40(Other*, volatile unsigned); };
void __fastcall FUN_00980BF0(State*);

// Inserts an entry into a chained hash table, growing it when needed.
// FUNCTION: 0x0099CA40
void HashTable::FUN_0099CA40(Other* other, volatile unsigned hash) {
 Table** self = &table;
 volatile int dummy = 0;
 Table* t = *self;
 if (!t) FUN_0099BFB0(8);
 else if (t->count * 5 > ((volatile Table*)t)->mask * 4 + 4) FUN_0099BFB0((((volatile Table*)t)->mask + 1) * 2);
 t = *(Table* volatile*)self;
 unsigned index = hash;
 index &= t->mask;
 ++t->count;
 t = *self;
 Object* entry = &(*self)->entries[index];
 if (entry->next == -2) {
  Holder temp; temp.ref = *other->ref; ++temp.ref->refs;
  GASValue* source = other->value; temp.value.FUN_00980E00(source, 0);
  temp.extra.FUN_00982A50((Value*)(source + 1));
  entry->Object::Object(-1, temp);
  if ((unsigned char)temp.extra.type >= 5) temp.extra.FUN_00983360();
  FUN_00980BF0((State*)&temp.value);
  RefObj* ref = temp.ref; --ref->refs; if (ref->refs == 0) ref->FUN_009802B0();
 } else {
  unsigned freeIndex = index;
  do { freeIndex = (freeIndex + 1) & t->mask; } while (t->entries[freeIndex].next != -2);
  Object* freeEntry = &t->entries[freeIndex];
  unsigned home = entry->holder.ref->hash & t->mask;
  if (home == index) {
   if (freeEntry) freeEntry->FUN_0099B830(*entry);
   entry->holder.FUN_0099B710(other);
   entry->next = freeIndex;
  } else {
   Object* prev = &t->entries[home];
   while ((unsigned)prev->next != index) prev = &t->entries[prev->next];
   if (freeEntry) freeEntry->FUN_0099B830(*entry);
   prev->next = freeIndex;
   entry->holder.FUN_0099B710(other);
   entry->next = -1;
  }
 }
}
