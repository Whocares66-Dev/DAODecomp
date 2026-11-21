struct ChunkedByteBuffer {
 unsigned size, capacity, unk8; unsigned char **chunks;
 void FUN_009D79A0(unsigned);
};
__forceinline void put(ChunkedByteBuffer* b, unsigned char v, int shift, int flag) {
 v = (v << shift) | flag;
 unsigned i = b->size >> 12;
 if (i >= b->capacity) b->FUN_009D79A0(i);
 b->chunks[i][b->size & 4095] = v;
 ++b->size;
}
// Writes a signed integer in two or three bytes to a chunked buffer.
// FUNCTION: 0x009D8D00
int __fastcall FUN_009D8D00(ChunkedByteBuffer** self, void*, int value) {
 if ((unsigned)(value + 0x800) <= 0xfff) {
  put(*self, (unsigned char)value, 4, 0);
  put(*self, (unsigned char)(value >> 4), 0, 0);
  return 2;
 }
 put(*self, (unsigned char)value, 4, 1);
 put(*self, (unsigned char)(value >> 4), 0, 0);
 put(*self, (unsigned char)(value >> 12), 0, 0);
 return 3;
}


