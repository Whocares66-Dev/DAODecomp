#include <windows.h>
#include "GRefCountBaseImpl.h"
#include "GFxResource.h"
struct RefObject;
struct RefOps
{
    void(__thiscall *add)(RefObject *) throw();
    void(__fastcall *release)(RefObject *, int) throw();
};
struct RefObject
{
    int unk0, unk4;
    RefOps *unk8;
};
struct ScaleformWrapper
{
    void FUN_0099ED30(int) throw();
};
struct StringData
{
    int unk0, unk4;
    volatile LONG refs;
    __forceinline LONG DropRef()
    {
        return InterlockedExchangeAdd(&refs, -1) - 1;
    }
};
int **__fastcall FUN_0090F280(int **) throw();
struct GString
{
    StringData *data;
    __forceinline GString() throw()
    {
        FUN_0090F280((int **)this);
    }
    __forceinline ~GString() throw()
    {
        StringData *p = data;
        if (p->DropRef() == 0)
            GMemory::Free(p);
    }
};
struct FormatData
{
    int refs;
    ScaleformWrapper *wrapper;
    int unk8;
    StringData *string;
    int unk10;
    GFxResource *res14;
    GFxResource *res18;
};
__forceinline void SetMode(GRefCountBaseImpl *p) throw()
{
    p->SetRefCountMode(1);
}
__forceinline void ReleaseRef(RefObject *p) throw()
{
    if (p)
        p->unk8->release(p, 0);
}
__forceinline void ReleaseData(FormatData *p) throw()
{
    if (p && --p->refs == 0)
    {
        if (p->wrapper)
            p->wrapper->FUN_0099ED30((int)p);
        if (p->res18)
            p->res18->Release();
        if (p->res14)
            p->res14->Release();
        StringData *s = p->string;
        if (s->DropRef() == 0)
            GMemory::Free(s);
        GMemory::Free(p);
    }
}
struct GFxTextFormat : GRefCountBaseImpl
{
    GString unk10, unk14;
    RefObject *unk18;
    FormatData *unk1C;
    unsigned unk20;
    unsigned short unk24, unk26;
    unsigned char unk28, unk29;
    unsigned short unk2A;
    GFxTextFormat &FUN_00925AC0(const GFxTextFormat &) throw();
    GFxTextFormat *FUN_009A0EE0(GFxTextFormat *, const GFxTextFormat &) const throw();
    __forceinline GFxTextFormat() throw()
        : unk18(0), unk1C(0), unk20(0xff000000), unk24(0), unk26(0), unk28(0), unk2A(0)
    {
        SetMode(this);
    }
    __forceinline ~GFxTextFormat() throw()
    {
        ReleaseData(unk1C);
        ReleaseRef(unk18);
    }
};
struct CursorState
{
    int pad[3];
    RefObject *unkC;
    int unk10;
    struct Entries
    {
        unsigned *data;
        int count;
    } *entries;
    unsigned index;
    struct Fallback
    {
        int first;
        int count;
    } *fallback;
    unsigned cursor;
    struct Item
    {
        int unk0;
        unsigned start;
        unsigned length;
        GFxTextFormat *format;
    };
    Item *FUN_00987770() throw();
    void FUN_00987850(int) throw();
    __forceinline void Cleanup() throw()
    {
        if (unkC)
            unkC->unk8->release(unkC, 0);
    }
};
struct Target_009898A0 : CursorState
{
};
struct Owner_009898A0
{
    int pad[4];
    struct List
    {
        void FUN_0098A5B0(void *) throw();
    } list;
    int pad14[4];
    unsigned short version;
    Target_009898A0 *FUN_009898A0(Target_009898A0 *, int) throw();
    GFxTextFormat *FUN_0098B7D0(GFxTextFormat *) throw();
    void FUN_0098B960(Owner_009898A0 *, GFxTextFormat *, unsigned, unsigned);
};
GFxTextFormat *__fastcall FUN_0098B7D0(void *, void *, GFxTextFormat *volatile) throw();
struct Run
{
    unsigned start, length;
    RefObject *format;
    __forceinline void Cleanup() throw()
    {
        if (format)
            format->unk8->release(format, 0);
    }
};
// Applies a text format to a range of runs.
// FUNCTION: 0x0098B960
void Owner_009898A0::FUN_0098B960(Owner_009898A0 *owner, GFxTextFormat *format, unsigned start, unsigned end)
{
    Owner_009898A0 *volatile self = this;
    Target_009898A0 cursor;
    FUN_009898A0(&cursor, start);
    if (end < start)
        end = start;
    int remaining;
    if (end == 0xffffffff)
        remaining = 0x7fffffff;
    else
    {
        remaining = end - start;
        if (remaining <= 0)
            goto finish;
    }
    do
    {
        if (cursor.cursor >= (unsigned)cursor.fallback->count)
            break;
        CursorState::Item *item = cursor.FUN_00987770();
        unsigned pos = item->start, length = item->length;
        unsigned from = start;
        if (from <= pos)
            from = pos;
        int storage[11];
        GFxTextFormat &temp = *(GFxTextFormat *)storage;
        temp.GFxTextFormat::GFxTextFormat();
        RefObject *result;
        if (item->format)
        {
            int mergedStorage[11];
            GFxTextFormat *merged = (GFxTextFormat *)mergedStorage;
            temp.FUN_00925AC0(*item->format->FUN_009A0EE0(merged, *format));
            merged->GFxTextFormat::~GFxTextFormat();
            result = (RefObject *)owner->FUN_0098B7D0(&temp);
        }
        else
            result = (RefObject *)owner->FUN_0098B7D0(format);
        unsigned count = remaining;
        unsigned available = length - from + pos;
        if (available < count)
            count = available;
        {
            Run run;
            run.start = from;
            run.length = count;
            if (result)
                result->unk8->add(result);
            run.format = result;
            Owner_009898A0 &destination = *self;
            destination.list.FUN_0098A5B0(&run);
            run.Cleanup();
        }
        remaining -= count;
        cursor.FUN_00987850(length + pos);
        if (result)
            result->unk8->release(result, 0);
        temp.GFxTextFormat::~GFxTextFormat();
    } while (remaining > 0);
finish:
    ++self->version;
    cursor.Cleanup();
}
