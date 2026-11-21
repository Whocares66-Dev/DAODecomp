struct ChunkedByteBuffer {
 unsigned size, capacity, unk8; unsigned char **chunks;
 void FUN_009D79A0(unsigned);
};
// Writes a signed integer in two or three bytes to a chunked buffer.
// FUNCTION: 0x009D8E20
int __fastcall FUN_009D8E20(ChunkedByteBuffer **self, void *, int value) {
 ChunkedByteBuffer *p = *self;
 unsigned i = p->size >> 12;
 if ((unsigned)(value + 0x800) <= 0xfff) {
  unsigned char b = (value << 4) | 2;
  if (i >= p->capacity) p->FUN_009D79A0(i);
  p->chunks[i][p->size & 0xfff] = b; ++p->size;
  p = *self; i = p->size >> 12;
  value >>= 4;
  if (i >= p->capacity) p->FUN_009D79A0(i);
  p->chunks[i][p->size & 0xfff] = value; ++p->size;
  return 2;
 }
 unsigned char b = (value << 4) | 3;
 if (i >= p->capacity) p->FUN_009D79A0(i);
 p->chunks[i][p->size & 0xfff] = b; ++p->size;
 p = *self; b = value >> 4; i = p->size >> 12;
 if (i >= p->capacity) p->FUN_009D79A0(i);
 p->chunks[i][p->size & 0xfff] = b; ++p->size;
 p = *self; i = p->size >> 12;
 value >>= 12;
 if (i >= p->capacity) p->FUN_009D79A0(i);
 p->chunks[i][p->size & 0xfff] = value; ++p->size;
 return 3;
}

