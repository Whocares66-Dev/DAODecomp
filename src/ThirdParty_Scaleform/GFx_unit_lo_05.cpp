#include "gfx/GRefCount.h"
#include <windows.h>

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <new>
#include "GFxResource.h"
#include "GFxFontData.h"
#include "GFxFontResource.h"

namespace
{
enum InPlace
{
    inPlace
};
} // namespace
static __forceinline void *operator new(size_t, void *storage, InPlace) throw()
{
    return storage;
}

static __forceinline void *AllocateFontData() throw()
{
    void *p = GMemory::Alloc(0x48);
    if (p)
    {
        ((GFxFontData *)p)->RefCount = GFC_REFCOUNT_KEY1;
        ((GFxFontData *)p)->pRefCountImpl = (GRefCountImpl *)UPInt(GFC_REFCOUNT_KEY2);
    }
    return p;
}

struct GFxImportFontPair
{
    GFxResource *resource;
    int value;
};

struct GFxImportFontKey
{
    unsigned value;
    GFxImportFontKey(const GFxImportFontKey &k)
    {
        value = k.value;
    }
};

struct GFxImportFontEntry
{
    char *name;
    GFxImportFontKey key;
    int flags;
};

struct GFxImportFontEntries
{
    GFxImportFontEntry *data;
    unsigned count;
};

void FUN_00918730();
void FUN_0091B9A0();

struct GFxImportResourceArray
{
    GFxResource **data;
    unsigned count;
};

struct GFxImportFontResolver
{
    char pad[0x1c];
    int binding;
    char pad20[0x20];
    GFxImportResourceArray array;
    int reserved;
    GLock lock;
    bool ResolveImportThroughFontLib(GFxImportFontEntries *);
};

// Creates font resources for the entries and appends an empty resource slot.
// From src/ThirdParty_Scaleform/0x0091BFE0_FUN_0091BFE0.cpp
// FUNCTION: 0x0091BFE0
bool GFxImportFontResolver::ResolveImportThroughFontLib(GFxImportFontEntries *entries)
{
    unsigned count = entries->count;
    unsigned i = 0;
    if (i < count)
        do
        {
            GFxImportFontEntry *entry = &entries->data[i];
            GFxImportFontPair pair;
            pair.resource = 0;
            pair.value = (int)&binding;
            GFxFontData *font = 0;
            void *fmem = AllocateFontData();
            if (fmem)
            {
                const char *name = entry->name + 12;
                font = ::new (fmem, inPlace) GFxFontData(name, 0);
            }
            else
                font = 0;
            font->Flags |= 0x40;
            void *mem = GMemory::Alloc(0x2c);
            GFxFontResource *p = mem ? ::new (mem, inPlace) GFxFontResource(font, (GFxResourceBinding *)&binding) : 0;
            if (pair.resource)
                pair.resource->Release();
            pair.resource = (GFxResource *)p;
            {
                const char *name = entry->name + 12;
                _ReadWriteBarrier();
                ((bool(__thiscall *)(GFxImportFontResolver *, GFxImportFontKey, void *, int))FUN_0091B9A0)(
                    this, entry->key, &pair.resource, (int)name);
            }
            font->Release();
            if (pair.resource)
                pair.resource->Release();
        } while (++i < entries->count);
    lock.Lock();
    GFxImportResourceArray *a = &array;
    unsigned n = a->count + 1;
    ((void(__thiscall *)(GFxImportResourceArray *, unsigned))FUN_00918730)(a, n);
    GFxResource **slot = &array.data[n - 1];
    if (*slot)
        (*slot)->Release();
    *slot = 0;
    lock.Unlock();
    return true;
}
