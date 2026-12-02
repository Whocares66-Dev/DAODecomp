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

// Forwards wide text and formatting to the general text routine with mode 1.
// FUNCTION: 0x0098D380
void GFxStyledTextMethods::FUN_0098D380(const wchar_t *text, unsigned length, GFxTextFormat *format,
                                        GFxTextParagraphFormat *paragraphFormat)
{
    FUN_0098C950(text, length, 1, format, paragraphFormat);
}
