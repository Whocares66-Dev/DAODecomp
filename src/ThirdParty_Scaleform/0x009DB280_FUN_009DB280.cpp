struct Ref;
struct Ops { void (__fastcall *addRef)(Ref*); void (__fastcall *release)(Ref*, int); };
struct Ref { int unk0, unk4; Ops* unk8; int pad[3]; int key; };
struct Pair { int unk0; Ref* unk4; Pair() {} Pair(const Pair&); };
Pair* __fastcall FUN_009DB160(Pair*, void*, const Pair*);
__forceinline void swapPairs(Pair& a, Pair& b) {
  Pair temp;
  temp.unk0 = a.unk0;
  if (a.unk4) a.unk4->unk8->addRef(a.unk4);
  temp.unk4 = a.unk4;
  a.unk0 = b.unk0;
  if (b.unk4) b.unk4->unk8->addRef(b.unk4);
  if (a.unk4) a.unk4->unk8->release(a.unk4,0);
  a.unk4 = b.unk4;
  b.unk0 = temp.unk0;
  if (temp.unk4) temp.unk4->unk8->addRef(temp.unk4);
  if (b.unk4) b.unk4->unk8->release(b.unk4,0);
  b.unk4 = temp.unk4;
  if (temp.unk4) temp.unk4->unk8->release(temp.unk4,0);
}
struct Container {
 Pair* entries; int count;
 int FUN_009DAC30(int); int FUN_009DABB0(int);
 void FUN_009DB1A0(int); void FUN_009DB200(unsigned,const Pair*);
 bool FUN_009DB280(int,int);
};
// Moves or swaps an entry to a new key.
// FUNCTION: 0x009DB280
bool Container::FUN_009DB280(int oldKey, int newKey) {
 if (oldKey == newKey) return true;
 int oldIndex = FUN_009DAC30(oldKey);
 if (oldIndex == -1) return false;
 int newIndex = FUN_009DABB0(newKey);
 if (newIndex < count && entries[newIndex].unk4->key == newKey) {
  swapPairs(entries[oldIndex], entries[newIndex]);
  if (entries[oldIndex].unk4) entries[oldIndex].unk4->key = oldKey;
 } else {
  Pair temp(entries[oldIndex]);
  FUN_009DB1A0(oldIndex);
  if (oldIndex < newIndex) --newIndex;
  FUN_009DB200(newIndex,&temp);
  if (temp.unk4) temp.unk4->unk8->release(temp.unk4,0);
 }
 if (entries[newIndex].unk4) entries[newIndex].unk4->key = newKey;
 return true;
}



