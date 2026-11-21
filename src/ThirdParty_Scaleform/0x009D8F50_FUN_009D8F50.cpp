struct ChunkedByteBuffer {
 unsigned size, count, unk8; unsigned char** blocks;
 void FUN_009D79A0(unsigned);
 void Push(const unsigned char*);
 __forceinline void PushInline(const unsigned char* p) {
  unsigned i = size >> 12;
  if (i >= count) FUN_009D79A0(i);
  blocks[i][size & 0xfff] = *p; ++size;
 }
};
__forceinline void WriteByte(ChunkedByteBuffer** self, unsigned char b) { (*self)->PushInline(&b); }
__forceinline void WriteByteCall(ChunkedByteBuffer** self, unsigned char b) { (*self)->Push(&b); }
// Writes two signed integers in a variable-length encoding.
// FUNCTION: 0x009D8F50
int __fastcall FUN_009D8F50(ChunkedByteBuffer** self, void*, int x, int y) {
 if ((unsigned)(x + 32) <= 63 && (unsigned)(y + 32) <= 63) {
  WriteByteCall(self, (x << 4) | 4);
  WriteByteCall(self, ((x >> 4) & 3) | (y << 2));
  return 2;
 }
 if ((unsigned)(x + 512) <= 1023 && (unsigned)(y + 512) <= 1023) {
  WriteByteCall(self, (x << 4) | 5);
  WriteByteCall(self, ((x >> 4) & 63) | (y << 6));
  WriteByteCall(self, y >> 2);
  return 3;
 }
 if ((unsigned)(x + 8192) <= 16383 && (unsigned)(y + 8192) <= 16383) {
  WriteByteCall(self, (x << 4) | 6);
  WriteByteCall(self, x >> 4);
  WriteByteCall(self, ((x >> 12) & 3) | (y << 2));
  WriteByteCall(self, y >> 6);
  return 4;
 }
 WriteByte(self, (x << 4) | 7);
 WriteByte(self, x >> 4);
 WriteByte(self, ((x >> 12) & 63) | (y << 6));
 WriteByte(self, y >> 2);
 WriteByte(self, y >> 10);
 return 5;
}

