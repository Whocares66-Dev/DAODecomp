struct Block { int unk0; char pad4[12]; int unk10, unk14; unsigned short unk18, unk1A, unk1C, unk1E; };
struct Item { char pad0[8]; Block* unk8; char padC[8]; Item* unk14; Item* unk18; struct Info* unk1C; unsigned short unk20, unk22, unk24, unk26; };
struct Info { int unk0; unsigned short unk4; };
class Owner { public: void FUN_009DD760(Item*, int); void FUN_009DD7E0(Item*, bool, unsigned); int FUN_009DF380(unsigned, unsigned, Block*); int FUN_009DF4E0(unsigned, unsigned, Item*); };
// Adjusts an item before attempting an allocation and updates its failure count.
// FUNCTION: 0x009DF4E0
int Owner::FUN_009DF4E0(unsigned a, unsigned b, Item* item) {
 Block* p = item->unk8;
 if (!p->unk0 && item->unk24 > a*2) {
  if (!p->unk10) { if (!p->unk14) FUN_009DD760(item,a); }
  else if (!p->unk14 && p->unk1E == item->unk1C->unk4 && p->unk1C > a*2) {
   bool before = p->unk18 == item->unk22;
   bool after = unsigned(p->unk18)+p->unk1C == unsigned(item->unk22)+item->unk24;
   if (before != after) FUN_009DD7E0(item,before,a);
  }
 }
 int result = FUN_009DF380(a,b,item->unk8);
 if (!result) ++item->unk26;
 unsigned short n = item->unk26;
 if (n > 16) { item->unk14->unk18 = item->unk18; item->unk18->unk14 = item->unk14; item->unk20 |= 0x4000; }
 else if (n && result) item->unk26 = n-1;
 return result;
}
