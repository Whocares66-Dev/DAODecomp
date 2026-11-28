#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)

struct FUN_00986B30
{
    int x[9];
    FUN_00986B30(int, int);
};
struct Owner
{
    int pad[4];
    void *FUN_00987690(void *);
};

int **__fastcall FUN_0090F280(int **);
struct RefObject;
struct RefOps
{
    void(__fastcall *add)(RefObject *);
    void(__fastcall *release)(RefObject *, int);
};
struct RefObject
{
    int a, b;
    RefOps *ops;
};
struct P10
{
    int *p;
    __forceinline P10()
    {
        FUN_0090F280(&p);
    }
};
struct P18
{
    RefObject *p;
    __forceinline P18() : p(0)
    {
    }
};
struct P1C
{
    int *p;
    __forceinline P1C() : p(0)
    {
    }
};
class GFxTextFormat : public GRefCountBaseImpl
{
  public:
    P10 unk10, unk14;
    P18 unk18;
    P1C unk1C;
    unsigned unk20;
    unsigned short unk24, unk26;
    unsigned char unk28, unk29;
    unsigned short unk2A;
    __forceinline GFxTextFormat() throw()
    {
        unk20 = 0xff000000;
        unk24 = 0;
        unk26 = 0;
        unk28 = 0;
        unk2A = 0;
        SetRefCountMode(1);
    }
    GFxTextFormat *FUN_009A10A0(GFxTextFormat *, GFxTextFormat *);
    virtual ~GFxTextFormat() throw();
    GFxTextFormat &FUN_00925AC0(const GFxTextFormat &);
};
struct RangeEntry
{
    int unk0;
    int start;
    int length;
    GFxTextFormat *format;
};
struct IndexRange
{
    RangeEntry *data;
    unsigned count;
};
struct CursorState
{
    int pad[3];
    RefObject *ref;
    int pad2[3];
    IndexRange *owner;
    unsigned index;
    RangeEntry *FUN_00987770();
    void FUN_00987800();
};
class Owner_009898A0
{
  public:
    CursorState *FUN_009898A0(CursorState *, unsigned);
    GFxTextFormat *FUN_00989F20(GFxTextFormat *, unsigned, unsigned);
};
// Collects and merges text formats across a range.

// From src/ThirdParty_Scaleform/0x00987690_FUN_00987690.cpp
// FUNCTION: 0x00987690
void *Owner::FUN_00987690(void *param_1)
{
    FUN_00986B30 *p = (FUN_00986B30 *)param_1;
    p->FUN_00986B30::FUN_00986B30((int)((char *)this + 0x10), (int)this);
    return param_1;
}

// From src/ThirdParty_Scaleform/0x00989F20_FUN_00989F20.cpp
// FUNCTION: 0x00989F20
GFxTextFormat *Owner_009898A0::FUN_00989F20(GFxTextFormat *out, unsigned start, unsigned end)
{
    CursorState cur;
    FUN_009898A0(&cur, start);
    if (end < start)
        end = start;
    int remaining = end == -1 ? 0x7fffffff : end - start;
    out->GFxTextFormat::GFxTextFormat();
    unsigned n = 0;
    while (remaining > 0)
    {
        unsigned limit = *(volatile unsigned *)&cur.owner->count;
        if (cur.index >= limit)
            break;
        RangeEntry *entry = cur.FUN_00987770();
        if (entry->format)
        {
            if (n++ == 0)
                out->FUN_00925AC0(*entry->format);
            else
            {
                int storage[11];
                GFxTextFormat *tmp = entry->format->FUN_009A10A0((GFxTextFormat *)storage, out);
                out->FUN_00925AC0(*tmp);
                ((GFxTextFormat *)storage)->GFxTextFormat::~GFxTextFormat();
            }
        }
        remaining -= entry->length;
        cur.FUN_00987800();
    }
    if (cur.ref)
        cur.ref->ops->release(cur.ref, 0);
    return out;
}
