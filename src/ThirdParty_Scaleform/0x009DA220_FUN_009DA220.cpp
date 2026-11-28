#include <string.h>
namespace GMemory
{
void *__stdcall Alloc(unsigned);
void __stdcall Free(void *);
} // namespace GMemory
struct SerializedUInt
{
    unsigned value;
    operator unsigned() const
    {
        return value;
    }
};
struct Item
{
    unsigned short a;
    short b;
    SerializedUInt c;
};
struct Array
{
    SerializedUInt size;
    unsigned unk4, unk8;
    Item **blocks;
};
struct ChunkedByteBuffer
{
    unsigned pos, count, capacity;
    unsigned char **pages;
    unsigned grow;
    void FUN_009D79A0(unsigned);
};
void FUN_009D7AA0(Array *, bool(__cdecl *)(Item *, Item *), int);
bool FUN_009D7110(Item *, Item *);
void __fastcall FUN_009D88D0(ChunkedByteBuffer **, SerializedUInt);
int __fastcall FUN_009D8AD0(ChunkedByteBuffer **, SerializedUInt);
__forceinline void Write(ChunkedByteBuffer **self, unsigned char b)
{
    ChunkedByteBuffer *p = *self;
    unsigned page = p->pos >> 12;
    if (page >= p->count)
        p->FUN_009D79A0(page);
    p->pages[page][p->pos & 0xfff] = b;
    ++p->pos;
}
__forceinline void WriteInline(ChunkedByteBuffer **self, unsigned char b)
{
    ChunkedByteBuffer *p = *self;
    unsigned page = p->pos >> 12;
    if (page >= p->count)
    {
        unsigned capacity = p->capacity;
        if (page >= capacity)
        {
            unsigned newCap = p->grow + capacity;
            void **q = (void **)GMemory::Alloc(newCap * sizeof(void *));
            if (p->pages)
            {
                memcpy(q, p->pages, p->count * 4);
                if (p->pages)
                    GMemory::Free(p->pages);
            }
            p->capacity += p->grow;
            p->pages = (unsigned char **)q;
        }
        p->pages[page] = (unsigned char *)GMemory::Alloc(0x1000);
        ++p->count;
    }
    p->pages[page][p->pos & 0xfff] = b;
    ++p->pos;
}
__forceinline void WriteInlinePtr(ChunkedByteBuffer *p, const unsigned char *b)
{
    unsigned page = p->pos >> 12;
    if (page >= p->count)
    {
        unsigned capacity = p->capacity;
        if (page >= capacity)
        {
            unsigned newCap = p->grow + capacity;
            void **q = (void **)GMemory::Alloc(newCap * sizeof(void *));
            if (p->pages)
            {
                memcpy(q, p->pages, p->count * 4);
                if (p->pages)
                    GMemory::Free(p->pages);
            }
            p->capacity += p->grow;
            p->pages = (unsigned char **)q;
        }
        p->pages[page] = (unsigned char *)GMemory::Alloc(0x1000);
        ++p->count;
    }
    p->pages[page][p->pos & 0xfff] = *b;
    ++p->pos;
}
__forceinline void WriteInlineVol(ChunkedByteBuffer **self, unsigned char b)
{
    unsigned char byte = b;
    WriteInlinePtr(*self, &byte);
}
// Serializes two segmented arrays into a chunked byte buffer.
// FUNCTION: 0x009DA220
void __fastcall FUN_009DA220(char *self)
{
    unsigned i;
    Array *first = (Array *)(self + 0x60);
    for (i = 0; i < first->size; ++i)
    {
        ChunkedByteBuffer **out = (ChunkedByteBuffer **)(self + 0x10);
        Item *item = &first->blocks[i >> 6][i & 63];
        unsigned a = item->a;
        Write(out, (unsigned char)a);
        a >>= 8;
        Write(out, (unsigned char)a);
        int b = item->b;
        Write(out, (unsigned char)b);
        b >>= 8;
        Write(out, (unsigned char)b);
        FUN_009D88D0(out, item->c);
    }
    Array *second = (Array *)(self + 0x74);
    FUN_009D7AA0(second, FUN_009D7110, 0);
    ChunkedByteBuffer **out = (ChunkedByteBuffer **)(self + 0x10);
    FUN_009D8AD0(out, second->size);
    for (i = 0; i < second->size; ++i)
    {
        Item *item = &(*(Item ***)(self + 0x80))[i >> 6][i & 63];
        unsigned a = item->a;
        WriteInline(out, (unsigned char)a);
        a >>= 8;
        WriteInlineVol(out, (unsigned char)a);
        unsigned b = (unsigned short)item->b;
        WriteInline(out, (unsigned char)b);
        b >>= 8;
        WriteInlineVol(out, (unsigned char)b);
        int c = (int)(unsigned)item->c;
        WriteInline(out, (unsigned char)c);
        c >>= 8;
        WriteInlineVol(out, (unsigned char)c);
    }
}
