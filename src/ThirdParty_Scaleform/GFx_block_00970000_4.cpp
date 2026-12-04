// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GAtomic.h"
#include "gfx/GMemory.h"
#include "gfx/GFxFontCacheManager.h"
#include "gfx/GFxGlyphCache.h"
#include "Math/VectorUA4f.h"

struct GFxFontCacheListNode
{
    GFxFontCacheListNode *prev;
    GFxFontCacheListNode *next;
    char pad8[7];
    unsigned char flags;
};

struct GFxFontCacheSweepState
{
    char pad0[0x14];
    bool enabled;
    bool flag15;
    bool flag16;
    char pad17;
    int resetCount;
    int counter;
    char pad20[0x764 - 0x20];
    char sub764[0x8fc - 0x764];
    GFxFontCacheListNode listHead;
    char pad90c[0x9fc - 0x90c];
    GLock lock;
};

struct GFxGlyphHashKey
{
    unsigned a;
    unsigned short b;
    unsigned char c, d;
};

struct GFxGlyphHashEntry
{
    int next;
    GFxGlyphHashKey key;
    int value;
};

struct GFxGlyphHashTable
{
    int count;
    unsigned mask;
    GFxGlyphHashEntry entries[1];
};

static __forceinline unsigned HashGlyphKey(const GFxGlyphHashKey &k)
{
    return k.d ^ k.c ^ k.b ^ (k.a >> 6) ^ k.a;
}

// Decrements a countdown under the lock; when it hits zero, clears bit 7 of
// every list node and refreshes.
// From src/ThirdParty_Scaleform/0x00972910_FUN_00972910.cpp
// FUNCTION: 0x00972910
void GFxFontCacheManagerImpl::UnlockAllGlyphs()
{
    GFxFontCacheSweepState *self = reinterpret_cast<GFxFontCacheSweepState *>(this);
    self->lock.Lock();
    if (self->enabled)
    {
        if (--self->counter == 0)
        {
            self->counter = self->resetCount;
            for (GFxFontCacheListNode *n = self->listHead.next; n != &self->listHead; n = n->next)
                n->flags &= 0x7f;
            reinterpret_cast<GFxGlyphSlotQueue *>(self->sub764)->UnlockAllGlyphs();
        }
    }
    self->flag15 = true;
    self->flag16 = true;
    self->lock.Unlock();
}

// Removes a key from a chained glyph hash table.
// From src/ThirdParty_Scaleform/0x00973950_FUN_00973950.cpp
// FUNCTION: 0x00973950
void __fastcall FUN_00973950(GFxGlyphHashTable **self, void *, const GFxGlyphHashKey *key)
{
    GFxGlyphHashTable *t = *self;
    if (!t)
        return;
    unsigned a = key->a;
    unsigned b = key->b;
    unsigned char d = key->d, c = key->c;
    unsigned index = ((a >> 6) ^ (unsigned short)b ^ c ^ d ^ a) & t->mask;

    GFxGlyphHashEntry *e = &t->entries[index];
    if (e->next == -2)
        return;
    if ((HashGlyphKey(e->key) & t->mask) != index)
        return;
    unsigned hash = index;
    int prev = -1;
    while ((HashGlyphKey(e->key) & t->mask) != hash || e->key.a != a || e->key.b != (unsigned short)b ||
           e->key.c != c || e->key.d != d)
    {
        prev = index;
        index = e->next;
        if (index == (unsigned)-1)
            return;
        e = &t->entries[index];
    }
    if (hash == index)
    {
        if (e->next != -1)
        {
            GFxGlyphHashEntry *src = &t->entries[e->next];
            e->next = -2;
            ((Math::VectorUA4f *)e)->VectorUA4f::VectorUA4f(src);
            e = src;
        }
    }
    else
        t->entries[prev].next = e->next;
    e->next = -2;
    --(*self)->count;
}
