struct Entry { unsigned flags; int unk4; unsigned value; char padC[0x14]; unsigned size; };
struct UnknownAt0;
struct Result { UnknownAt0* owner; int unk4; int index; float unkC; unsigned char flag; };
int FUN_009AF820(UnknownAt0*, int*, const char*);
struct UnknownAt0 {
 Entry** entries; char pad4[0x70]; unsigned char flags;
 Result FUN_009B00E0(int arg);
};
// Finds an entry and returns its associated handle when its range is valid.
// FUNCTION: 0x009B00E0
Result UnknownAt0::FUN_009B00E0(int arg) {
 Result r;
 int i = FUN_009AF820(this, &arg, "");
 int zero = 0;
 if (i != -1) {
  Entry* e = entries[i];
  unsigned v = e->value;
  bool flag = (e->flags >> 31) & 1;
  if (flag) { v &= 0xffffff; if (v == 0xffffff) v = -1; }
  unsigned n = flag != zero ? ((unsigned char*)&e->value)[3] : e->size;
  if (v <= v + n) {
   r.unkC = 0.0f; r.index = i; r.owner = this; r.unk4 = zero; r.flag = (flags >> 2) & 1;
   return r;
  }
 }
 r.unkC = 0.0f; r.owner = (UnknownAt0*)zero; r.index = zero; r.flag = zero; r.unk4 = zero;
 return r;
}

