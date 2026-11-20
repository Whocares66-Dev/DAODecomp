class ChunkedByteBuffer {
public:
 unsigned int unk0, unk4, unk8;
 unsigned char **unkC;
 void FUN_009D79A0(unsigned int);
};
// Writes a signed integer in one or two bytes to a chunked buffer.
// FUNCTION: 0x009D8C50
int __fastcall FUN_009D8C50(ChunkedByteBuffer **self, void *, int value) {
 ChunkedByteBuffer *p = *self;
 unsigned int index = p->unk0 >> 12;
 if ((unsigned int)(value + 64) <= 127) {
  unsigned char b = value * 2;
  if (index >= p->unk4) p->FUN_009D79A0(index);
  p->unkC[index][p->unk0 & 4095] = b;
  ++p->unk0;
  return 1;
 }
 unsigned char b = value * 2 | 1;
 if (index >= p->unk4) p->FUN_009D79A0(index);
 p->unkC[index][p->unk0 & 4095] = b;
 ++p->unk0;
 p = *self;
 index = p->unk0 >> 12;
 value >>= 7;
 if (index >= p->unk4) p->FUN_009D79A0(index);
 p->unkC[index][p->unk0 & 4095] = (unsigned char)value;
 ++p->unk0;
 return 2;
}

