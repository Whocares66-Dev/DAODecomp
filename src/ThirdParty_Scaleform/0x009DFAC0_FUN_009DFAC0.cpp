struct Item;
struct Group { char pad0[6]; unsigned short unk6; Item* unk8; Item* unkC; Item* unk10; Item* unk14; char pad18[4]; unsigned short unk1C; };
struct Item { char pad0[4]; Item* next; Group* unk8; char padC[4]; Item* nextGroup; char pad14[8]; Group* group; unsigned short flags; unsigned short unk22; unsigned short size; };
struct Owner { char pad0[0x2c]; Item* sentinel; Item* first; unsigned count;
 bool FUN_009DCF80(Item*); int FUN_009DF4E0(unsigned,unsigned,Item*); void FUN_009DF780(Item*); void FUN_009DF860(Item*,Item*,unsigned); Item* FUN_009DF920(Item*); int FUN_009DFAC0(unsigned,unsigned);
};
// Finds a suitable item, combining adjacent items when needed.
// FUNCTION: 0x009DFAC0
int Owner::FUN_009DFAC0(unsigned a, unsigned b) {
 unsigned limit = count >> 1; Item* p = first; unsigned i = 0;
 do {
  if (p == (Item*)&sentinel) break;
  if (!(p->flags & 0x8000)) {
   if (p->size >= a) { FUN_009DF780(p); return FUN_009DF4E0(a,b,p); }
   Item* q = FUN_009DF920(p);
   if (q) { if (q->unk8->unk1C >= a) return FUN_009DF4E0(a,b,q); break; }
  }
  p = p->next; ++i;
 } while (i <= limit);
 p = first;
 if (p != (Item*)&sentinel) do {
  if (!(p->flags & 0x8000)) {
   Group* g = p->group; unsigned total = 0; Item* q = p;
   if (q != (Item*)&g->unk8) do {
    if ((q->flags & 0x8000) || (q != p && !FUN_009DCF80(q))) break;
    if (q->size >= a) { FUN_009DF780(q); return FUN_009DF4E0(a,b,q); }
    total += q->size;
    if (g->unk6 && q == g->unk14 && total + g->unk6 >= a) { total += g->unk6; g->unk6 = 0; }
    if (total >= a) { FUN_009DF860(p,q,total); return FUN_009DF4E0(a,b,p); }
    q = q->nextGroup;
   } while (q != (Item*)&g->unk8);
  }
  p = p->next;
 } while (p != (Item*)&sentinel);
 return 0;
}

