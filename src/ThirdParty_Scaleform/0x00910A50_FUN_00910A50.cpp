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
