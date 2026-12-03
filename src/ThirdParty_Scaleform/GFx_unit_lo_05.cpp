#include "gfx/GRefCount.h"
#include <windows.h>

#define _interlockedbittestandset crt_interlockedbittestandset
#define _interlockedbittestandreset crt_interlockedbittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#pragma intrinsic(_ReadWriteBarrier)
#include <new>
#include "GFxResource.h"
#include "GFxFontData.h"
#include "GFxFontResource.h"

// Storage stays with the caller if construction throws. VC8 otherwise emits
// an unwind handler for the standard placement delete.
namespace
{
enum InPlace
{
    inPlace
};
} // namespace
__forceinline void *operator new(size_t, void *storage, InPlace) throw()
{
    return storage;
}

__forceinline void *AllocateFontData() throw()
{
    void *p = GMemory::Alloc(0x48);
    if (p)
    {
        ((GFxFontData *)p)->RefCount = GFC_REFCOUNT_KEY1;
        ((GFxFontData *)p)->pRefCountImpl = (GRefCountImpl *)UPInt(GFC_REFCOUNT_KEY2);
    }
    return p;
}
struct Pair
{
    GFxResource *resource;
    int value;
};
struct Key
{
    unsigned value;
    Key(const Key &k)
    {
        value = k.value;
    }
};
struct Entry
{
    char *name;
    Key key;
    int unk8;
};
struct Entries
{
    Entry *data;
    unsigned count;
};
struct ResourceArray
{
    GFxResource **data;
    unsigned count;
    void FUN_00918730(unsigned);
};
struct State
{
    char pad[0x1c];
    int unk1C;
    char pad20[0x20];
    ResourceArray array;
    int unk48;
    GLock lock;
    bool FUN_0091B9A0(Key, void *, int);
    bool ResolveImportThroughFontLib(Entries *);
};
// Creates font resources for the entries and appends an empty resource slot.
// From src/ThirdParty_Scaleform/0x0091BFE0_FUN_0091BFE0.cpp
// FUNCTION: 0x0091BFE0
bool State::ResolveImportThroughFontLib(Entries *entries)
{
    unsigned count = entries->count;
    unsigned i = 0;
    if (i < count)
        do
        {
            Entry *entry = &entries->data[i];
            Pair pair;
            pair.resource = 0;
            pair.value = (int)&unk1C;
            GFxFontData *font = 0;
            void *fmem = AllocateFontData();
            if (fmem)
            {
                const char *name = entry->name + 12;
                font = ::new (fmem, inPlace) GFxFontData(name, 0);
            }
            else
                font = 0;
            font->unk1C |= 0x40;
            void *mem = GMemory::Alloc(0x2c);
            GFxFontResource *p = mem ? ::new (mem, inPlace) GFxFontResource(font, (GFxResourceBinding *)&unk1C) : 0;
            if (pair.resource)
                pair.resource->Release();
            pair.resource = (GFxResource *)p;
            {
                const char *name = entry->name + 12;
                _ReadWriteBarrier();
                FUN_0091B9A0(entry->key, &pair.resource, (int)name);
            }
            font->Release();
            if (pair.resource)
                pair.resource->Release();
        } while (++i < entries->count);
    lock.Lock();
    ResourceArray *a = &array;
    unsigned n = a->count + 1;
    a->FUN_00918730(n);
    GFxResource **slot = &array.data[n - 1];
    if (*slot)
        (*slot)->Release();
    *slot = 0;
    lock.Unlock();
    return true;
}

// Candidate for 0x0091FDC0 FUN_0091FDC0. Check: python tools/daocheck.py <this
// file>

class GFxASCharacter
{
  public:
    char pad0[0x8e];
    unsigned char unk8E;
    void vfunction40(unsigned char v);
};

typedef void(__thiscall *RefFunc)(void *);
typedef struct
{
    int unk0;
    int unk4;
    RefFunc *unk8;
} RefObject;
typedef struct
{
    int unk0;
    int unk4;
    RefObject *unk8;
    int unkC;
    int unk10;
} Value;
