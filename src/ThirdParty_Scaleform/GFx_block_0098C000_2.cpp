#include "gfx/GArray.h"
#include "gfx/GRefCount.h"
#include "GFxStyledText.h"

struct Entry;
// Resize for these 12-byte range entries is out of line at 0x00986B80.
template <> void GArrayDataBase<Entry>::Resize(UPInt);

struct ScaleformUnknown
{
    unsigned short *data;
    unsigned count;
    int unk8;
    GFxTextParagraphFormat *unkC;
    GArrayDataBase<Entry> unk10;
    unsigned unk1C;

    unsigned short *FUN_00984FC0(unsigned);
    int FUN_009850D0();
    unsigned FUN_00985120();
    void FUN_0098BC90(Ref *, GFxTextParagraphFormat *);
};

unsigned short *ScaleformUnknown::FUN_00984FC0(unsigned index)
{
    if (data && index < count)
        return data + index;
    return 0;
}

int ScaleformUnknown::FUN_009850D0()
{
    if (count > 0)
    {
        if (*FUN_00984FC0(count - 1) == 0)
            return 1;
    }
    return 0;
}

unsigned ScaleformUnknown::FUN_00985120()
{
    unsigned length = count;
    if (length > 0 && (unsigned char)FUN_009850D0())
        --length;
    return length;
}

struct Owner
{
    ScaleformUnknown *unk0;
    Owner &FUN_0098B8D0(Owner &);
    __forceinline void Release();
};

void Owner::Release()
{
    ScaleformUnknown *p = unk0;
    if (p)
    {
        p->unk10.Resize(0);
        if (p->unk10.Data)
            GMemory::Free(p->unk10.Data);
        GFxTextParagraphFormat *format = p->unkC;
        if (format)
            format->Release();
        GMemory::Free(p);
    }
}

struct List
{
    Owner *unk0;
    unsigned unk4;
    void FUN_0098C1B0(unsigned);
    void FUN_0098C2F0(unsigned, Owner &);
};

struct Iterator
{
    List *list;
    int index;

    __forceinline bool Valid() const
    {
        if (!list)
            return false;
        if (index < 0)
            return false;
        if (index < (int)list->unk4)
            return true;
        return false;
    }
};

struct GFxTextAllocator
{
    ScaleformUnknown *FUN_0098B530();
    ScaleformUnknown *FUN_0098B930(const ScaleformUnknown *);
};

GFxTextAllocator *__fastcall FUN_00989E90(void *);

// The shared header omits these nonvirtual text routines.
struct GFxStyledTextMethods : GFxStyledText
{
    ScaleformUnknown *FUN_0098C3D0(GFxTextParagraphFormat *);
    unsigned FUN_0098C950(const wchar_t *, unsigned, int, GFxTextFormat *, GFxTextParagraphFormat *);
    void FUN_0098D380(const wchar_t *, unsigned, GFxTextFormat *, GFxTextParagraphFormat *);
};

__declspec(noinline) Owner &Owner::FUN_0098B8D0(Owner &other)
{
    ScaleformUnknown *p = unk0;
    if (p != other.unk0 && p)
    {
        p->unk10.Resize(0);
        if (p->unk10.Data)
            GMemory::Free(p->unk10.Data);
        GFxTextParagraphFormat *format = p->unkC;
        if (format)
            format->Release();
        GMemory::Free(p);
    }
    unk0 = other.unk0;
    other.unk0 = 0;
    return *this;
}

// Appends a paragraph and initializes its format and starting position.
// FUNCTION: 0x0098C3D0
ScaleformUnknown *GFxStyledTextMethods::FUN_0098C3D0(GFxTextParagraphFormat *format)
{
    GFxStyledTextMethods *self = this;
    volatile int pos = 0;
    if (reinterpret_cast<List *>(&self->b)->unk4 > 0)
    {
        ScaleformUnknown *last =
            reinterpret_cast<List *>(&self->b)->unk0[reinterpret_cast<List *>(&self->b)->unk4 - 1].unk0;
        pos = last->FUN_00985120() + last->unk1C;
    }
    Owner item;
    item.unk0 = FUN_00989E90(self)->FUN_0098B530();
    unsigned size = reinterpret_cast<List *>(&self->b)->unk4;
    List *array = reinterpret_cast<List *>(&self->b);
    size += 1;
    array->FUN_0098C1B0(size);
    array->unk0[size - 1].FUN_0098B8D0(item);
    item.Release();
    ScaleformUnknown *result = array->unk0[reinterpret_cast<List *>(&self->b)->unk4 - 1].unk0;
    if (!format)
        format = self->unk20;
    result->FUN_0098BC90(self->unk10, format);
    result->unk1C = pos;
    return result;
}

// Appends allocated data and sets its cumulative offset.
// FUNCTION: 0x0098C4A0
void __fastcall FUN_0098C4A0(GFxStyledText *object, void *, const ScaleformUnknown *source)
{
    int offset = 0;
    if (reinterpret_cast<List *>(&object->b)->unk4 > 0)
    {
        ScaleformUnknown *last =
            reinterpret_cast<List *>(&object->b)->unk0[reinterpret_cast<List *>(&object->b)->unk4 - 1].unk0;
        offset = last->FUN_00985120();
        offset += last->unk1C;
    }
    ScaleformUnknown *arg = FUN_00989E90(object)->FUN_0098B930(source);
    List *list = reinterpret_cast<List *>(&object->b);
    unsigned count = list->unk4 + 1;
    list->FUN_0098C1B0(count);
    list->unk0[count - 1].FUN_0098B8D0(*(Owner *)&arg);
    if (arg)
    {
        GArrayDataBase<Entry> *ranges = &arg->unk10;
        ranges->Resize(0);
        void *p = ranges->Data;
        if (p)
            GMemory::Free(p);
        ScaleformUnknown *p2 = (ScaleformUnknown *volatile &)arg;
        GFxTextParagraphFormat *format = p2->unkC;
        if (format)
            format->Release();
        GMemory::Free(p2);
    }
    reinterpret_cast<List *>(&object->b)->unk0[reinterpret_cast<List *>(&object->b)->unk4 - 1].unk0->unk1C = offset;
}

// Inserts a copy at the iterator and sets its starting text offset, or appends
// it at the end.
// FUNCTION: 0x0098C630
ScaleformUnknown *__fastcall FUN_0098C630(GFxStyledText *self, void *, const Iterator &it,
                                          const ScaleformUnknown *source)
{
    if (!it.Valid())
        return ((ScaleformUnknown * (__thiscall *)(GFxStyledText *, const ScaleformUnknown *)) FUN_0098C4A0)(self,
                                                                                                             source);

    unsigned index = it.index;
    unsigned offset = 0;
    if (index > 0)
    {
        ScaleformUnknown *prev = reinterpret_cast<List *>(&self->b)->unk0[--index].unk0;
        index = it.index;
        offset = prev->FUN_00985120();
        offset += prev->unk1C;
    }

    Owner temp = {FUN_00989E90(self)->FUN_0098B930(source)};
    List *paragraphs = reinterpret_cast<List *>(&self->b);
    List *savedList = paragraphs;
    paragraphs->FUN_0098C2F0(index, temp);
    ScaleformUnknown *remaining = static_cast<ScaleformUnknown *volatile &>(temp.unk0);
    if (remaining)
    {
        GArrayDataBase<Entry> *ranges = &remaining->unk10;
        ranges->Resize(0);
        void *mem = ranges->Data;
        if (mem)
            GMemory::Free(mem);
        GFxTextParagraphFormat *cb = remaining->unkC;
        if (cb)
            cb->Release();
        GMemory::Free(remaining);
        paragraphs = static_cast<List *volatile &>(savedList);
    }
    ScaleformUnknown *inserted = paragraphs->unk0[index].unk0;
    inserted->unk1C = offset;
    return inserted;
}

// Forwards wide text and formatting to the general text routine with mode 1.
// FUNCTION: 0x0098D380
void GFxStyledTextMethods::FUN_0098D380(const wchar_t *text, unsigned length, GFxTextFormat *format,
                                        GFxTextParagraphFormat *paragraphFormat)
{
    FUN_0098C950(text, length, 1, format, paragraphFormat);
}
