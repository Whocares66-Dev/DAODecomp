#include <string.h>
#include "gfx/GMemory.h"

struct GFxPackFont;
struct GFxPackFontOps
{
    void *pad[13];
    int(__thiscall *count)(GFxPackFont *);
};

struct GFxPackFont
{
    GFxPackFontOps *ops;
    __forceinline int Count()
    {
        return ops->count(this);
    }
};

struct GFxTextureGlyphData;
struct GFxPackFontHolder
{
    int pad[3];
    GFxPackFont *font;
    GFxTextureGlyphData *data;
};

struct GFxPackFontArray
{
    GFxPackFontHolder **data;
    unsigned size;
};

struct GFxPackGlyphArray
{
    void *data;
    unsigned size;
    unsigned capacity;
    __declspec(noalias) void ReserveCapacity(unsigned); // 0x00979560
    __forceinline void Reserve(unsigned n)
    {
        unsigned flags = capacity >> 30;
        if (flags)
        {
            if ((unsigned char)(flags >> 1) & 1)
            {
                if (n < (capacity & 0x3fffffff))
                    return;
            }
            if ((flags & 1) && !n)
                return;
        }
        capacity = (capacity & 0xc0000000) | n;
        if (!n)
        {
            if (data)
                GMemory::Free(data);
            data = 0;
        }
        else if (data)
            data = GMemory::Realloc(data, n * 40);
        else
        {
            data = GMemory::Alloc(n * 40);
            memset(data, 0, n * 40);
        }
    }
};

struct GFxPackConfig
{
    int pad[10];
    int limit;
};

struct GFxPackHashEntry
{
    int value;
    int pad[4];
};

struct GFxPackHashTable
{
    int pad;
    unsigned size;
    GFxPackHashEntry entries[1];
};

struct GFxGlyphPackerRunner
{
    GFxPackConfig *config;
    int pad[0x158 / 4];
    GFxPackHashTable *table;
    __declspec(noalias) void FUN_0097A8E0(GFxPackGlyphArray *, GFxPackFontHolder *);
    __declspec(noalias) int PackGlyphRects(GFxPackGlyphArray *); // 0x0097A630
    __declspec(noalias) void FUN_00979930(GFxPackGlyphArray *, int);
    void GenerateFontBitmaps(GFxPackFontArray *);
};

// Builds and packs glyph records for fonts without existing texture data.
// From src/ThirdParty_Scaleform/0x0097AB80_FUN_0097AB80.cpp
// FUNCTION: 0x0097AB80
void GFxGlyphPackerRunner::GenerateFontBitmaps(GFxPackFontArray *input)
{
    unsigned i = 0;
    unsigned total = 0;
    for (; i < input->size; ++i)
    {
        GFxPackFontHolder *item = input->data[i];
        if (!item->data && (!config->limit || item->font->Count() <= config->limit))
            total += input->data[i]->font->Count();
    }
    GFxPackGlyphArray glyphs = {0, 0, 0};
    glyphs.ReserveCapacity(total);
    if (table)
    {
        unsigned n = table->size;
        for (unsigned j = 0; j <= n; ++j)
        {
            if (table->entries[j].value != -2)
                table->entries[j].value = -2;
        }
        GMemory::Free(table);
        table = 0;
    }
    for (i = 0; i < input->size; ++i)
    {
        GFxPackFontHolder *item = input->data[i];
        if (!item->data && (!config->limit || item->font->Count() <= config->limit))
            FUN_0097A8E0(&glyphs, input->data[i]);
    }
    int n = PackGlyphRects(&glyphs);
    FUN_00979930(&glyphs, n);
    GFxPackGlyphArray cleanup = glyphs;
    cleanup.Reserve(0);
    if (cleanup.data)
        GMemory::Free(cleanup.data);
}
