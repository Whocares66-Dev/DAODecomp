class Unknown { public: int pad0; unsigned unk4; unsigned short* FUN_00984FC0(unsigned); bool FUN_009850F0(); };
// Checks whether the final character is a line ending.
// FUNCTION: 0x009850F0
bool Unknown::FUN_009850F0() {
 if (unk4 > 0) {
  unsigned short c = *FUN_00984FC0(unk4 - 1);
  return (c == 13 || c == 10) ? 1 : 0;
 }
 return false;
}
