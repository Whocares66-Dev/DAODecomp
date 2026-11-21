struct ChunkedByteBuffer {
 unsigned int size, count, unk8; char **chunks;
 void FUN_009D79A0(unsigned int);
};
struct ByteWriter {
 ChunkedByteBuffer *buffer;
 void Write16(unsigned int);
 void FUN_009D89B0(int);
};
void __fastcall FUN_009D88D0(ChunkedByteBuffer **, void*, unsigned int);
void __fastcall FUN_0099E960(void*, void*);
struct GRefCountBaseImpl { virtual ~GRefCountBaseImpl() throw(); int unk4, unk8, unkC; };
struct GFxFontCompactor : GRefCountBaseImpl {
 ByteWriter unk10;
 unsigned unk14[18];
 unsigned unk5C, unk60, unk64, unk68, unk6C, unk70, unk74, unk78, unk7C, unk80, unk84;
 unsigned unk88, unk8C, unk90, unk94;
 void FUN_009DA6E0(char *, unsigned, unsigned, int, int, int);
};
// Writes a null-terminated string and fields to the chunked buffer, then resets state.
// FUNCTION: 0x009DA6E0
void GFxFontCompactor::FUN_009DA6E0(char *s, unsigned a, unsigned b, int c, int d, int e) {


 char ch = *s;
 while (ch) {
  ChunkedByteBuffer *buf = unk10.buffer;
  unsigned index = buf->size >> 12;
  if (index >= buf->count) buf->FUN_009D79A0(index);
  buf->chunks[index][buf->size & 0xfff] = ch;
  ++buf->size;
  ch = *++s;
 }
 ChunkedByteBuffer *buf = unk10.buffer;
 unsigned index = buf->size >> 12;
 if (index >= buf->count) buf->FUN_009D79A0(index);
 buf->chunks[index][buf->size & 0xfff] = 0;
 ++buf->size;
 ByteWriter *writer = &unk10;
 unk88 = writer->buffer->size;
 writer->Write16(a);
 writer->Write16(b);
 writer->FUN_009D89B0(c);
 writer->FUN_009D89B0(d);
 writer->FUN_009D89B0(e);
 unk8C = 0;
 unk90 = 0;
 unk94 = unk10.buffer->size;
 ((void (__thiscall *)(ChunkedByteBuffer **, unsigned))FUN_009D88D0)(&writer->buffer, 0);
 ((void (__thiscall *)(ChunkedByteBuffer **, unsigned))FUN_009D88D0)(&writer->buffer, 0);
 ((void (__thiscall *)(void *))FUN_0099E960)(&unk5C);
 unk60 = 0;
 unk74 = 0;
}




