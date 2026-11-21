struct Ref { int unk0, unk4, unk8, unkC; unsigned hash; };
struct RefHolder { int state; Ref* target; int rest[3]; void Release(); };
struct FUN_00933D40_T { FUN_00933D40_T* FUN_00933D40(const int*); };
void __fastcall FUN_009808A0(int*);
struct Table { int count; unsigned mask; RefHolder entries[1]; };
struct Key { Ref* ref; };
__forceinline bool Equal(Ref* const& r, Key* k) { if (!r->unk8) FUN_009808A0((int*)r); return k->ref->unk8 == r->unk8; }
// Removes a matching entry from the hash table and repairs its chain.
// FUNCTION: 0x00934E40
void __fastcall FUN_00934E40(Table** self, void*, Key** key) {
 Table* t = *self;
 if (!t) return;
 unsigned current = (*key)->ref->hash & t->mask;
 RefHolder* e = &t->entries[current];
 if (e->state == -2 || (e->target->hash & t->mask) != current) return;
 unsigned bucket = current, prev = -1;
 do {
  if ((e->target->hash & t->mask) == bucket) {
   if (Equal(e->target, *key)) {
    if (bucket == current) {
     if (e->state != -1) {
      RefHolder* n = &(*self)->entries[e->state];
      e->Release();
      ((FUN_00933D40_T*)e)->FUN_00933D40((const int*)n);
      e = n;
     }
    } else {
     (*self)->entries[prev].state = e->state;
    }
    e->Release();
    --(*self)->count;
    return;
   }
  }
  prev = current;
  current = e->state;
  if (current == -1) return;
  t = *self;
  e = &t->entries[current];
 } while (true);
}
