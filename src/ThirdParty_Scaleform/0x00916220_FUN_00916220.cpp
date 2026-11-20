class Stub {
public:
 char pad0[0x15]; unsigned char unk15; char pad16[6];
 int unk1C[2]; int unk24; int unk28; int unk2C; int unk30; unsigned char* unk34;
 void FUN_00915C40(int);
 bool FUN_00915AF0();
 __forceinline unsigned short Read16() { unk15 = 0; if (unk2C - unk28 < 2) FUN_00915C40(2); unsigned short v = (unk34[unk28 + 1] << 8) | unk34[unk28]; unk28 += 2; return v; }
 int FUN_00916220();
};
void FUN_00910540(Stub*, const char*, ...);
// Reads a tag header and records its end position.
// FUNCTION: 0x00916220
int Stub::FUN_00916220() {
 int word = Read16();
 int type = word >> 6;
 unsigned int length = word & 63;
 if (length == 63) {
  unk15 = 0;
  if (unk2C - unk28 < 4) FUN_00915C40(4);
  length = (unk34[unk28 + 3] << 24) | (unk34[unk28 + 2] << 16) | (unk34[unk28 + 1] << 8) | unk34[unk28];
  unk28 += 4;
 }
 if (FUN_00915AF0()) FUN_00910540(this, "---------------Tag type = %d, Tag length = %d\n", type, length);
 unk1C[unk24] = unk30 - unk2C + unk28 + length;
 ++unk24;
 return type;
}

