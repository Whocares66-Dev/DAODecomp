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
// Writes an unsigned integer in a variable-length encoding to the buffer.
// FUNCTION: 0x009D8AD0
int __fastcall FUN_009D8AD0(ChunkedByteBuffer** self, void*, unsigned value) {
 if (value <= 0x3f) { WriteByte(self, (unsigned char)(value << 2)); return 1; }
 if (value <= 0x3fff) {
  WriteByte(self, (unsigned char)((value << 2) | 1));
  WriteByte(self, (unsigned char)(value >> 6)); return 2;
 }
 if (value <= 0x3fffff) {
  WriteByteCall(self, (unsigned char)((value << 2) | 2));
  WriteByteCall(self, (unsigned char)(value >> 6));
  WriteByteCall(self, (unsigned char)(value >> 14)); return 3;
 }
 WriteByteCall(self, (unsigned char)((value << 2) | 3));
 WriteByteCall(self, (unsigned char)(value >> 6));
 WriteByteCall(self, (unsigned char)(value >> 14));
 WriteByteCall(self, (unsigned char)(value >> 22)); return 4;
}
