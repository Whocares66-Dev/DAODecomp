#include <new>
#include <intrin.h>

// From src/ThirdParty_Scaleform/0x009DF1C0_FUN_009DF1C0.cpp
struct Key_9DF1C0
{
    unsigned a;
    union {
        unsigned middle;
        struct
        {
            unsigned short b;
            unsigned char c, d;
        };
    };
    union {
        unsigned tail;
        struct
        {
            unsigned char e, f, g;
            signed char h;
        };
    };
};

__forceinline unsigned Hash_9DF1C0(const Key_9DF1C0 &k)
{
    return (k.h & 0xff) ^ (k.f * 2) ^ k.g ^ k.e ^ k.d ^ k.c ^ k.b ^ (k.a >> 6) ^ k.a;
}

struct Pair_9DF1C0
{
    const Key_9DF1C0 &key;
    const unsigned &value;
};

struct Value_9DF1C0
{
    Key_9DF1C0 key;
    unsigned value;

    __forceinline Value_9DF1C0(const Pair_9DF1C0 &p)
    {
        const Key_9DF1C0 &source = p.key;
        key.a = source.a;
        key.middle = source.middle;
        _ReadBarrier();
        const unsigned &v = p.value;
        key.tail = source.tail;
        value = v;
    }

    __forceinline void operator=(const Pair_9DF1C0 &p)
    {
        key = p.key;
        value = p.value;
    }
};

struct Entry_9DF1C0
{
    unsigned next;
    Value_9DF1C0 value;

    __forceinline Entry_9DF1C0(const Entry_9DF1C0 &other) : next(other.next), value(other.value)
    {
    }
};

struct Table_9DF1C0
{
    unsigned count, mask;
    Entry_9DF1C0 entries[1];
};

class Holder
{
  public:
    Table_9DF1C0 *table;
    void FUN_009DD3C0(unsigned);
    void FUN_009DF1C0(const Pair_9DF1C0 &, unsigned);
};

// Inserts a key and value, relocating an occupied entry and repairing its
// collision chain.
// FUNCTION: 0x009DF1C0
void Holder::FUN_009DF1C0(const Pair_9DF1C0 &pair, unsigned hash)
{
    if (!table)
    {
        FUN_009DD3C0(8);
    }
    else if (table->count * 5 > table->mask * 4 + 4)
    {
        FUN_009DD3C0(table->mask * 2 + 2);
    }

    hash &= table->mask;
    ++table->count;
    Table_9DF1C0 *const t = table;
    Entry_9DF1C0 *entry = &t->entries[hash];
    if (entry->next == -2)
    {
        Value_9DF1C0 incoming(pair);
        entry->next = -1;
        _WriteBarrier();
        entry->value = incoming;
        return;
    }

    unsigned freeIndex = hash;
    do
    {
        freeIndex = (freeIndex + 1) & t->mask;
    } while (t->entries[freeIndex].next != -2);

    Entry_9DF1C0 *freeEntry = &t->entries[freeIndex];
    unsigned home = Hash_9DF1C0(entry->value.key) & t->mask;
    if (home == hash)
    {
        if (freeEntry)
        {
            freeEntry->Entry_9DF1C0::Entry_9DF1C0(*entry);
        }
        entry->value = pair;
        entry->next = freeIndex;
    }
    else
    {
        unsigned oldHome = Hash_9DF1C0(entry->value.key) & t->mask;
        Entry_9DF1C0 *prev = &t->entries[oldHome];
        while (prev->next != hash)
        {
            prev = &t->entries[prev->next];
        }
        if (freeEntry)
        {
            freeEntry->Entry_9DF1C0::Entry_9DF1C0(*entry);
        }
        prev->next = freeIndex;
        entry->value = pair;
        entry->next = -1;
    }
}

// From src/ThirdParty_Scaleform/0x009DFED0_FUN_009DFED0.cpp
namespace GMemory
{
void __stdcall Free(void *);
}
struct FUN_009D0C90
{
    void Dispose();
};
struct Holder_9DFED0;
struct Buffer_9DFED0;
class GFxGlyphRasterCache;
void __fastcall FUN_009DEF50(GFxGlyphRasterCache *);
void __fastcall FUN_009D78F0(Holder_9DFED0 *);
void __fastcall FUN_009DD130(Buffer_9DFED0 *);
void __fastcall FUN_009DD1E0(Buffer_9DFED0 *);
struct GTexture
{
    class ChangeHandler
    {
      public:
        virtual ~ChangeHandler()
        {
        }
        char pad[0x10];
    };
};
struct Entry_9DFED0
{
    void *pad[2];
    void(__fastcall **vtable)(Entry_9DFED0 *, int);
};
class GFxGlyphRasterCache
{
  public:
    ~GFxGlyphRasterCache();
    char data[0x7ac];
};
// Releases the object's owned buffers and embedded resources.
// FUNCTION: 0x009DFED0
GFxGlyphRasterCache::~GFxGlyphRasterCache()
{
    char *p = (char *)this;
    FUN_009DEF50(this);
    FUN_009D78F0((Holder_9DFED0 *)(p + 0x7a8));
    if (*(void **)(p + 0x7a4))
        GMemory::Free(*(void **)(p + 0x7a4));
    FUN_009DD1E0((Buffer_9DFED0 *)(p + 0x78c));
    FUN_009DD130((Buffer_9DFED0 *)(p + 0x748));
    if (*(void **)(p + 0x710))
        GMemory::Free(*(void **)(p + 0x710));
    if (*(void **)(p + 0x704))
        GMemory::Free(*(void **)(p + 0x704));
    ((FUN_009D0C90 *)(p + 0x6e8))->Dispose();
    if (*(void **)(p + 0x6e4))
        GMemory::Free(*(void **)(p + 0x6e4));
    ((FUN_009D0C90 *)(p + 0x6c8))->Dispose();
    ((FUN_009D0C90 *)(p + 0x6b4))->Dispose();
    if (*(void **)(p + 0x37c))
        GMemory::Free(*(void **)(p + 0x37c));
    if (*(void **)(p + 0x370))
        GMemory::Free(*(void **)(p + 0x370));
    ((FUN_009D0C90 *)(p + 0x354))->Dispose();
    if (*(void **)(p + 0x350))
        GMemory::Free(*(void **)(p + 0x350));
    ((FUN_009D0C90 *)(p + 0x30c))->Dispose();
    ((FUN_009D0C90 *)(p + 0x2f8))->Dispose();
    if (*(void **)(p + 0x2ec))
        GMemory::Free(*(void **)(p + 0x2ec));
    if (*(void **)(p + 0x2e0))
        GMemory::Free(*(void **)(p + 0x2e0));
    Entry_9DFED0 *e = *(Entry_9DFED0 **)(p + 0x2d4);
    if (e)
        e->vtable[1](e, 0);
    e = *(Entry_9DFED0 **)(p + 0x2bc);
    if (e)
        e->vtable[1](e, 0);
    int i = 31;
    GTexture::ChangeHandler *h = (GTexture::ChangeHandler *)(p + 0x2c0);
    do
    {
        --h;
        --i;
        h->GTexture::ChangeHandler::~ChangeHandler();
    } while (i >= 0);
    if (*(void **)(p + 0x38))
        GMemory::Free(*(void **)(p + 0x38));
    ((FUN_009D0C90 *)(p + 0x1c))->Dispose();
}
