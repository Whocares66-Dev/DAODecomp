#include "GFxFontCompactor.h" // verified class header (tools/adopt.py)
struct ChunkedByteBuffer
{
    unsigned int size, count, unk8;
    char **chunks;
    void FUN_009D79A0(unsigned int);
};
struct ByteWriter
{
    ChunkedByteBuffer *buffer;
    void Write16(unsigned int);
    void FUN_009D89B0(int);
};
void __fastcall FUN_009D88D0(ChunkedByteBuffer **, void *, unsigned int);
void __fastcall FUN_0099E960(void *, void *);

// Writes a null-terminated string and fields to the chunked buffer, then resets
// state.
// From src/ThirdParty_Scaleform/0x009DA6E0_FUN_009DA6E0.cpp
// FUNCTION: 0x009DA6E0
void __fastcall FUN_009DA6E0(GFxFontCompactor *self, void *, char *s, unsigned a, unsigned b, int c, int d, int e)
{

    char ch = *s;
    while (ch)
    {
        ChunkedByteBuffer *buf = reinterpret_cast<ByteWriter *>(&self->unk10)->buffer;
        unsigned index = buf->size >> 12;
        if (index >= buf->count)
            buf->FUN_009D79A0(index);
        buf->chunks[index][buf->size & 0xfff] = ch;
        ++buf->size;
        ch = *++s;
    }
    ChunkedByteBuffer *buf = reinterpret_cast<ByteWriter *>(&self->unk10)->buffer;
    unsigned index = buf->size >> 12;
    if (index >= buf->count)
        buf->FUN_009D79A0(index);
    buf->chunks[index][buf->size & 0xfff] = 0;
    ++buf->size;
    ByteWriter *writer = reinterpret_cast<ByteWriter *>(&self->unk10);
    (*reinterpret_cast<unsigned *>(reinterpret_cast<char *>(self) + 0x88)) = writer->buffer->size;
    writer->Write16(a);
    writer->Write16(b);
    writer->FUN_009D89B0(c);
    writer->FUN_009D89B0(d);
    writer->FUN_009D89B0(e);
    (*reinterpret_cast<unsigned *>(reinterpret_cast<char *>(self) + 0x8C)) = 0;
    (*reinterpret_cast<unsigned *>(reinterpret_cast<char *>(self) + 0x90)) = 0;
    (*reinterpret_cast<unsigned *>(reinterpret_cast<char *>(self) + 0x94)) =
        reinterpret_cast<ByteWriter *>(&self->unk10)->buffer->size;
    ((void(__thiscall *)(ChunkedByteBuffer **, unsigned))FUN_009D88D0)(&writer->buffer, 0);
    ((void(__thiscall *)(ChunkedByteBuffer **, unsigned))FUN_009D88D0)(&writer->buffer, 0);
    ((void(__thiscall *)(void *))FUN_0099E960)(const_cast<int *>(&self->unk5C));
    self->unk60 = 0;
    self->unk74 = 0;
}
