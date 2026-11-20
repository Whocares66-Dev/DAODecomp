int __stdcall FUN_00908FC5(void*);
int __stdcall FUN_00908FF7(int,int,int);
int __stdcall lgLcdClose(int);
typedef struct {
 char pad0[0x84]; int unk84; int unk88; char pad8c[0x14]; int unka0[5]; int unkb4; char padb8[0x10]; int unkc8; int unkcc;
 void FUN_008985E0(int,int);
} LCD;
// Stores connection settings, connects if needed, and reopens the LCD device.
// FUNCTION: 0x008985E0
void LCD::FUN_008985E0(int a,int b) {
 unkc8=a; unkcc=b;
 if (unk84 == -1) {
  if (FUN_00908FC5(unka0)) return;
  unk84=unkb4; unk88=-1;
 }
 if (unk88 != -1) { lgLcdClose(unk88); unk88=-1; }
 FUN_00908FF7(unk84,unkc8,unkcc);
}
