#include <new>
#include <string.h>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct Item {
 int unk0[23];
 __forceinline Item() {
  memset(unk0+4,0,16); memset(unk0+10,0,16);
  Clear();
 }
 __forceinline void Clear() {
  unk0[1]=0; unk0[0]=0; unk0[14]=0; unk0[15]=0; unk0[20]=0; unk0[21]=0; unk0[19]=0;
  unk0[8]=0; unk0[9]=0; _ReadWriteBarrier(); memset(unk0+10,0,16);
  unk0[2]=0; unk0[3]=0; memset(unk0+4,0,16); unk0[22]=0;
 }
};
void __fastcall FUN_00426F60(int*);
void FUN_0042EE30();
typedef void (__thiscall *Insert)(void*, Item*, Item*);
// Appends unk0 default-initialized element to the container.
// FUNCTION: 0x0042F740
void __fastcall FUN_0042F740(Item** p) {
 Item* end = p[1];
 if (end < p[2]) {
  p[1] = end + 1;
  if (end) end->Clear();
  return;
 }
 Item value;
 ((Insert)&FUN_0042EE30)(p, end, &value);
 FUN_00426F60((int*)&value);
}
