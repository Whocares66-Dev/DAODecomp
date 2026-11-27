struct Entry {
  int unk0;
  unsigned short unk4;
  short unk6;
  int unk8;
  int unkC;
  unsigned short unk10;
  short unk12;
  float unk14;
};
struct Data {
  char pad0[0x68];
  Entry *unk68;
  unsigned unk6C;
};
struct Object {
  char pad0[0x10];
  Data *unk10;
  char pad14[8];
  int unk1C;
  unsigned char FUN_009DB870(float a, int b, unsigned char c, unsigned d,
                             unsigned e, unsigned f, float g);
};
// Compares the last entry with the supplied attributes.
// FUNCTION: 0x009DB870
unsigned char Object::FUN_009DB870(float a, int b, unsigned char c, unsigned d,
                                   unsigned e, unsigned f, float g) {
  Data *data = unk10;
  if (!data->unk6C)
    return false;
  if (!unk1C)
    return false;
  Entry *entry = &data->unk68[*(volatile unsigned *)&data->unk6C - 1];
  if (entry->unkC)
    return false;
  return (int)(entry->unk8 == b && entry->unk4 == (unsigned)a &&
               (*(unsigned char *)&entry->unk10 & 1) == c &&
               (entry->unk10 & 6) == d && (entry->unk10 & 0xc0) == e &&
               (entry->unk10 & 0x30) == f && entry->unk14 == g);
}
