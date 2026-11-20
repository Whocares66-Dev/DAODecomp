struct ChunkedByteBuffer {
    unsigned int pos, count, capacity;
    unsigned char **pages;
    void FUN_009D79A0(unsigned int);
};
__forceinline void writeByteVol(ChunkedByteBuffer *p, unsigned char b) {
    unsigned int page = p->pos >> 12;
    if (page >= p->count) { p->FUN_009D79A0(page); b = (volatile unsigned char&)b; }
    unsigned char x = b;
    unsigned int offset = p->pos & 0xfff;
    unsigned char *dest = p->pages[page];
    dest[offset] = x;
    ++p->pos;
}
__forceinline void writeByte(ChunkedByteBuffer *p, unsigned char b) {
    unsigned int page = p->pos >> 12;
    if (page >= p->count) p->FUN_009D79A0(page);
    p->pages[page][p->pos & 0xfff] = b;
    ++p->pos;
}
__forceinline void lastByte(ChunkedByteBuffer *p, unsigned char b) {
    unsigned int page = p->pos >> 12;
    unsigned char byte = b;
    if (page >= p->count) p->FUN_009D79A0(page);
    p->pages[page][p->pos & 0xfff] = byte;
    ++p->pos;
}
// Writes a 32-bit value as four bytes into the chunked buffer.
// FUNCTION: 0x009D88D0
void __fastcall FUN_009D88D0(ChunkedByteBuffer **self, void*, unsigned int value)
{
    writeByte(*self, (unsigned char)value);
    writeByteVol(*self, (unsigned char)(value >> 8));
    writeByteVol(*self, (unsigned char)(value >> 16));
    lastByte(*self, (unsigned char)(value >> 24));
}




