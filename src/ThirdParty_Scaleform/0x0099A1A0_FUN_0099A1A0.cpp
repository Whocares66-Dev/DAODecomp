struct Holder { void FUN_00994170(unsigned, unsigned); };
struct FUN_009966E0_owner : Holder { int* FUN_009966E0(); unsigned FUN_009968D0(float, float); };
struct FUN_0099A1A0_owner {
 char pad0[0x10]; FUN_009966E0_owner* unk10; char pad14[0x38]; float unk4C, unk50; char pad54[0x10];
 unsigned short bit0:1, bit1:1, bits2:3, bit5:1, bit6:1, rest:9;
 __forceinline bool b1() { return bit1 != 0; }
 __forceinline bool b5() { return bit5 != 0; }
 __forceinline bool b6() { return bit6 != 0; }
 void FUN_00999880(unsigned, bool);
 void FUN_0099A1A0(float, float, unsigned);
};
// Updates the position and selection from a coordinate pair.
// FUNCTION: 0x0099A1A0
void FUN_0099A1A0_owner::FUN_0099A1A0(float x, float y, unsigned flags) {
 if (flags & 1) {
  float* p = (float*)unk10->FUN_009966E0();
  float a = x - p[0]; float b = y - p[1];
  unk4C = a; unk50 = b;
  unsigned i = unk10->FUN_009968D0(a,b);
  if (i != -1) {
   FUN_00999880(i, bit1 != 0);
   if ((bool)bit1 && !(bool)bit5) {
    bit5 = 1;
    if (!(bool)bit6) unk10->FUN_00994170(i,i);
   }
  }
 }
}







