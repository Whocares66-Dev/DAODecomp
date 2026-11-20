union Offset { int value; unsigned bits; };
class GFileConstants {
public:
 char pad[0x48];
 int unk48;
 int unk4C;
 void FUN_00916F80(int);
};
class GZLibFile {
public:
 char pad[0x10];
 GFileConstants* unk10;
 int FUN_00917040(Offset, int);
};
// Seeks within the compressed file and returns the resulting position.
// FUNCTION: 0x00917040
int GZLibFile::FUN_00917040(Offset offsetArg, int origin) {
 int& offset = offsetArg.value;
 if (!unk10) return -1;
 if (unk10->unk48) return unk10->unk4C;
 switch (origin) {
 case 2:
  unk10->FUN_00916F80(0x7fffffff);
  if (!offset) break;
  offset += unk10->unk4C;
  unk10->FUN_00916F80(offset);
  break;
 case 1:
  offset += unk10->unk4C;
 case 0:
  unk10->FUN_00916F80(offset);
  break;
 }
 return unk10->unk4C;
}
