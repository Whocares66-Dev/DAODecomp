struct Ref { int unk0, unk4, unk8, unkC; unsigned hash; };
struct Object { int next; Ref* ref; int rest[7]; Object* FUN_0099B830(const Object&); };
struct Owner;
void __fastcall FUN_009252B0(Owner*);
void __fastcall FUN_009808A0(int*);
struct Table { int count; unsigned mask; Object entries[1]; };
struct Key { Ref* ref; };
__forceinline bool Equal(Ref* const& r, Key* k) { if (!r->unk8) FUN_009808A0((int*)r); return k->ref->unk8 == r->unk8; }
// Removes a matching entry from the hash table and repairs its chain.
// FUNCTION: 0x0099B8E0
void __fastcall FUN_0099B8E0(Table** self, void*, Key** key) {
 Table* t = *self;
 if (!t) return;
 unsigned current = (*key)->ref->hash & t->mask;
 Object* e = &t->entries[current];
 if (e->next == -2 || (e->ref->hash & t->mask) != current) return;
 unsigned bucket = current, prev = -1;
 do {
  if ((e->ref->hash & t->mask) == bucket) {
   if (Equal(e->ref, *key)) {
    if (bucket == current) {
     if (e->next != -1) {
      Object* n = &(*self)->entries[e->next];
      FUN_009252B0((Owner*)e);
      e->FUN_0099B830(*n);
      e = n;
     }
    } else {
     (*self)->entries[prev].next = e->next;
    }
    FUN_009252B0((Owner*)e);
    --(*self)->count;
    return;
   }
  }
  prev = current;
  current = e->next;
  if (current == -1) return;
  t = *self;
  e = &t->entries[current];
 } while (true);
}



