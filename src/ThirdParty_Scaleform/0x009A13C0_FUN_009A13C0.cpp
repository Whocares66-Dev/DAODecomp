struct Fields;
struct Sub { void FUN_0090F390(int); };
struct Fields {
 char pad0[0x14]; Sub sub; char pad18[8]; unsigned int unk20; unsigned short unk24; char pad26[4]; unsigned short unk2A;
 void FUN_009A0C20(const char*, int);
 void FUN_00985A80(float);
 void FUN_009A0E20(unsigned char);
 void FUN_009A0E80(unsigned char);
 void FUN_009A0280(unsigned char);
 static void __stdcall FUN_009A02A0(unsigned char);
 void FUN_009A13C0();
};
// Initializes text formatting defaults.
// FUNCTION: 0x009A13C0
void Fields::FUN_009A13C0() {
 unk20 &= 0xff000000;
 unk2A |= 1;
 FUN_009A0C20("Times New Roman", -1);
 FUN_00985A80(12.0f);
 FUN_009A0E20(0);
 FUN_009A0E80(0);
 FUN_009A0280(0);
 FUN_009A02A0(0);
 unk20 |= 0xff000000;
 unk2A &= 0xfbfd;
 unk24 = 0;
 sub.FUN_0090F390(0);
 unk2A &= 0xfeff;
}

