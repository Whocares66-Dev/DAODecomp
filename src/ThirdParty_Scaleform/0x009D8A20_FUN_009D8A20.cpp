class ChunkedByteBuffer {
public:
 unsigned int size, count, unk8;
 unsigned char** chunks;
 void FUN_009D79A0(unsigned int);
};
// Writes a compact integer to a chunked byte buffer.
// FUNCTION: 0x009D8A20
int __fastcall FUN_009D8A20(ChunkedByteBuffer** self, void*, unsigned int value) {
 ChunkedByteBuffer* b = *self;
 unsigned int index = b->size >> 12;
 if (value <= 127) {
  unsigned char c = (unsigned char)(value * 2);
  if (index >= b->count) b->FUN_009D79A0(index);
  b->chunks[index][b->size & 4095] = c;
  ++b->size;
  return 1;
 }
 unsigned char c = (unsigned char)(value * 2 | 1);
 if (index >= b->count) b->FUN_009D79A0(index);
 b->chunks[index][b->size & 4095] = c;
 ++b->size;
 b = *self;
 index = b->size >> 12;
 value >>= 7;
 if (index >= b->count) b->FUN_009D79A0(index);
 b->chunks[index][b->size & 4095] = (unsigned char)value;
 ++b->size;
 return 2;
}
