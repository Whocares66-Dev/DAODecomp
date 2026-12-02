#include "gfx/GRefCount.h"
#include "GFxResource.h"
#include "GFxFont.h"

struct Tag;
struct ResourceResult;
struct ResourceId;
class GFxLoadProcess;

#define pad60                                                                                                          \
    pad60;                                                                                                             \
    GFxFontDataCompactedGfx() throw();                                                                                 \
    void FUN_00961A10(GFxLoadProcess *, const Tag &)
#include "GFxFontDataCompactedGfx.h"
#undef pad60

#define unk20                                                                                                          \
    unk20;                                                                                                             \
    GFxFontDataCompactedSwf() throw();                                                                                 \
    void FUN_009629C0(GFxLoadProcess *, const Tag &)
#include "GFxFontDataCompactedSwf.h"
#undef unk20

#define fontData                                                                                                       \
    fontData;                                                                                                          \
    void FUN_00963DA0(GFxLoadProcess *, const Tag &)
#include "GFxFontData.h"
#undef fontData

#include "GFxStream.h"

#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#define unk310                                                                                                         \
    unk310;                                                                                                            \
    ResourceResult FUN_0091EBA0(ResourceId, GFxFont *)
#include "GFxLoadProcess.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#undef unk310

struct Tag
{
    int type;
    int unk4;
    int size;
};
struct ResourceId
{
    unsigned id;
    ResourceId(unsigned v) : id(v)
    {
    }
    ResourceId(const ResourceId &r) : id(r.id)
    {
    }
};
struct ResourceResult
{
    int type;
    GFxResource *resource;
};
struct LoadData
{
    char pad[0x2c];
    int flag;
};
struct LoadState
{
    char pad[0x10];
    LoadData *data;
};
struct ChildData
{
    int present;
    char pad4[0xc];
    unsigned flags;
};
struct Child
{
    char pad[0x48];
    ChildData data;
};
__forceinline ChildData *GetData(Child *ch, bool &result)
{
    result = false;
    return ch->data.present ? &ch->data : 0;
}

__forceinline int Enabled(GFxLoadProcess *input)
{
    LoadState *state = reinterpret_cast<LoadState *>(input->loadStates.p);
    LoadData *data = state->data;
    return data->flag;
}
void FUN_009105E0(char *, int, int);
template <class T> __forceinline T *AllocFont(unsigned size)
{
    void *p = GMemory::Alloc(size);
    if (p)
    {
        ((int *)p)[1] = 0x56471e89;
        ((unsigned *)p)[2] = 0x9fe1234a;
        return ::new (p) T;
    }
    return 0;
}
// Reads a font definition and registers its resource.
// From src/ThirdParty_Scaleform/0x00910A50_FUN_00910A50.cpp
// FUNCTION: 0x00910A50
void __stdcall FUN_00910A50(GFxLoadProcess *input, const Tag &tag)
{
    GFxStream *s = reinterpret_cast<GFxStream *>(input->unk310);
    if (!s)
        s = reinterpret_cast<GFxStream *>(&input->stream);
    unsigned short value = s->ReadU16();
    FUN_009105E0(reinterpret_cast<char *>(input) + 0x1c, (int)"  Font: id = %d\n", value);
    ResourceId id(value);
    Child *ch = reinterpret_cast<Child *>(input->child);
    ChildData *data = &ch->data;
    bool flag = false;
    ChildData *opt = data->present ? data : 0;
    if (opt && (opt->flags & 0x10))
        flag = true;
    GFxFont *font;
    if (tag.type == 0x3ed)
    {
        GFxFontDataCompactedGfx *f = AllocFont<GFxFontDataCompactedGfx>(0x74);
        font = reinterpret_cast<GFxFont *>(f);
        f->FUN_00961A10(input, tag);
    }
    else if ((tag.type == 0x30 || tag.type == 0x4b) && !flag && Enabled(input))
    {
        GFxFontDataCompactedSwf *f = AllocFont<GFxFontDataCompactedSwf>(0x80);
        font = reinterpret_cast<GFxFont *>(f);
        f->FUN_009629C0(input, tag);
    }
    else
    {
        GFxFontData *f = AllocFont<GFxFontData>(sizeof(GFxFontData));
        font = reinterpret_cast<GFxFont *>(f);
        f->FUN_00963DA0(input, tag);
    }
    ResourceResult r = input->FUN_0091EBA0(ResourceId(value), font);
    if (!r.type && r.resource)
        r.resource->Release();
    if (font)
        font->Release();
}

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

// From src/ThirdParty_Scaleform/0x0091FDC0_FUN_0091FDC0.cpp
// FUNCTION: 0x0091FDC0
void GFxASCharacter::vfunction40(unsigned char v)
{
    unk8E = v;
}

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
// Copies the value and updates its referenced object.
// From src/ThirdParty_Scaleform/0x009254D0_FUN_009254D0.cpp
// FUNCTION: 0x009254D0
Value *__fastcall FUN_009254D0(Value *self, int, const Value *other)
{
    self->unk0 = other->unk0;
    self->unk4 = other->unk4;
    RefObject *p = other->unk8;
    if (p)
        p->unk8[0](p);
    if (self->unk8)
        ((void(__fastcall *)(void *, int))self->unk8->unk8[1])(self->unk8, 0);
    self->unk8 = other->unk8;
    self->unkC = other->unkC;
    self->unk10 = other->unk10;
    return self;
}
