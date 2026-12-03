// The original translation unit of the object 0x00000000..0xFFFFFFFF (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextHighlight.h"
// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <string.h>
#include "GImage.h"

struct FUN_009DC060_Data
{
    unsigned unk0, unk4, unk8;
    union {
        unsigned char unkC;
        struct
        {
            unsigned char kind : 3;
        };
    };
    FUN_009DC060_Data() : unkC(0)
    {
    }
    __forceinline FUN_009DC060_Data &operator=(const FUN_009DC060_Data &s)
    {
        unk0 = s.unk0;
        unk4 = s.unk4;
        unk8 = s.unk8;
        unkC = s.unkC;
        return *this;
    }
    void FUN_009DC060(const FUN_009DC060_Data *src);
};

struct Entry
{
    unsigned unk0, unk4, unk8, start, len, unk14;
    FUN_009DC060_Data data;
    Entry() : unk0(-1), unk4(0), unk8(-1), start(0), len(0), unk14(0)
    {
    }
    __forceinline Entry &operator=(const Entry &s)
    {
        unk0 = s.unk0;
        unk4 = s.unk4;
        unk8 = s.unk8;
        start = s.start;
        len = s.len;
        unk14 = s.unk14;
        data = s.data;
        return *this;
    }
};

struct List
{
    Entry *entries;
    unsigned count;
};

struct Context
{
    List *list;
    unsigned pos;
    int unk8;
    Entry result;
    unsigned mask;
    void FUN_009DC0B0();
};

// Selects the next matching range and combines its data with overlapping
// ranges.

struct Stub9DBE60
{
    int unk0;
    unsigned unk4;
    unsigned unk8;
    bool Check() const;
    void FUN_009DC2F0();
    void FUN_009DC3F0(unsigned amount);
};

// Advances the offset if the stream is not at its limit.

struct Receiver
{
    void FUN_009DC410(void *a, void *b, void *c);
    Receiver *FUN_009DC4C0(Receiver *p, void *a, void *b);
};

struct Element
{
    int a, b, c, d, e, f, g, h, i;
    char j;
};

struct Array
{
    Element *data;
    unsigned size;
    void FUN_00991A30(unsigned);
    void FUN_009DC4E0(unsigned, const Element &);
};

// Inserts an element into the array, shifting subsequent elements.

class ScaleformObject
{
  public:
    char pad[0x2a];
    short state;
    void FUN_0095E830(int value);
    int FUN_009DC8F0(int value);
};

class GFxGlyphRasterCache
{
  public:
    int pad0[0xb5];
    GImage *image;
    void FUN_009DCFD0(GImage *, int, int, unsigned, unsigned);
};

// Copies a rectangle of image rows into a reusable image buffer.

struct Node
{
    int pad[0x13d8 / 4];
    Node *next;
};

struct Buffer
{
    Node *head;
    int unk4;
    int unk8;
    int unkC;
};

void __stdcall Free(void *ptr);

// Frees the linked nodes, then resets the buffer.

struct FUN_009DD290
{
    int unk0, unk4, unk8, unkC, unk10;
    FUN_009DD290 &operator=(const FUN_009DD290 &other);
};

class GFx_PagedPairArray
{
  public:
    struct Page
    {
        unsigned unk0;
        unsigned mask;
    };

    struct Key
    {
        unsigned unk0;
        unsigned short unk4;
        unsigned char unk6, unk7, unk8, unk9, unkA;
        signed char unkB;
    };

    Page *page;
    int FUN_009DECC0(const Key *key);
    int FUN_009DD520(const Key *key, unsigned bucket);
};

// Looks up a key in its hash bucket and returns -1 if the table is unallocated.

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <intrin.h>

extern "C" double __cdecl floor(double);

int __fastcall FUN_0095E830(void *object, void *unused, int value);

struct FUN_009DC040_Arg
{
    int unk0;
    int unk4;
};

void FUN_009DBE70(FUN_009DC040_Arg *, int, int, int);

// Forwards three values and the object's +4 field to FUN_009DBE70.


// Copies fields selected by source flags, merging the nonzero low three flag
// bits.

struct Output
{
    int words[9];
    unsigned char tail;
};

struct FUN_009DC280
{
    int pad[3];
    int values[9];
    unsigned char tail;

    void Copy(Output *out);
};

struct Header
{
    int unk0;
    unsigned int limit;
};

struct Cursor
{
    Header *unk0;
    int unk4;
    unsigned int index;
    int pad0c[3];
    int unk18;
    int unk1c;
    void FUN_009DC2D0(int unused);
};

__declspec(noinline) char __fastcall FUN_009DC020(Cursor *p)
{
    return !(p->index < p->unk0->limit && p->unk1c != 0);
}

__declspec(noinline) void __fastcall FUN_009DC0B0(Cursor *p);

// Forwards to the cursor helpers, invoking the second when the predicate is
// false.

#pragma intrinsic(_ReadWriteBarrier)

struct Data
{
    int a, b, c;
    char d;
    void FUN_009DC060(const Data *);
};



struct State
{
    int a, b, c, d, e, f, g, h, i;
    char j;
    __forceinline State &operator=(const State &s)
    {
        a = s.a;
        b = s.b;
        c = s.c;
        d = s.d;
        e = s.e;
        f = s.f;
        g = s.g;
        h = s.h;
        i = s.i;
        j = s.j;
        return *this;
    }
};

struct FUN_009DC410
{
    volatile int unk00;
    volatile int unk04;
    volatile int unk08;
    volatile int unk0C;
    volatile int unk10;
    volatile int unk14;
    volatile int unk18;
    volatile int unk1C;
    volatile int unk20;
    int pad24[3];
    volatile unsigned char unk30;
    unsigned char pad31;
    unsigned char pad32;
    unsigned char pad33;
    volatile int unk34;
    FUN_009DC410 *FUN_009DC410_fn(int a, int b, int c);
};

void __fastcall FUN_009DC0B0(FUN_009DC410 *);

// FUNCTION: 0x009DBE60
bool GFxTextHighlighterPosIterator::IsFinished() const
{
    return CurGlyphIndex >= NumGlyphs;
}

// FUNCTION: 0x009DC060
void GFxTextHighlightInfo::Append(const GFxTextHighlightInfo &other)
{
    if (other.HasUnderlineStyle())
        SetUnderlineStyle(other.GetUnderlineStyle());
    if (other.HasBackgroundColor())
    {
        const GColor color = other.BackgroundColor;
        Flags |= Flag_Background;
        BackgroundColor = color;
    }
    if (other.HasTextColor())
    {
        const GColor color = other.TextColor;
        Flags |= Flag_TextColor;
        TextColor = color;
    }
    if (other.HasUnderlineColor())
    {
        const GColor color = other.UnderlineColor;
        Flags |= Flag_UnderlineColor;
        UnderlineColor = color;
    }
}

// From src/ThirdParty_Scaleform/0x009DC0B0_FUN_009DC0B0.cpp
// FUNCTION: 0x009DC0B0
void Context::FUN_009DC0B0()
{
    Entry result;
    unsigned end;
    do
    {
        end = -1;
        for (unsigned i = 0, count = list->count; i < count; ++i)
        {
            const Entry *__restrict e = &list->entries[i];
            unsigned mask = e->data.unkC & this->mask;
            if (mask)
            {
                unsigned pos = this->pos;
                if (e->len > 0 && pos >= e->start && pos < e->start + e->len)
                {
                    if (!result.unk4)
                    {
                        result = *e;
                        result.len -= pos - result.start;
                        result.start = this->pos;
                        if (result.start + result.len > end)
                        {
                            result.len = end - result.start;
                            end = result.len + result.start;
                        }
                    }
                    else if ((e->data.unkC & this->mask) != this->mask)
                    {
                        result.data.FUN_009DC060(&e->data);
                        unsigned limit = e->start + e->len;
                        if (limit >= result.start + result.len)
                            limit = result.start + result.len;
                        result.len = limit - result.start;
                        end = result.len + result.start;
                    }
                }
                if (e->start > this->pos)
                {
                    if (end >= e->start)
                        end = e->start;
                    if (result.unk4 && result.start + result.len > end)
                        result.len = end - result.start;
                }
            }
        }
        this->result = result;
        this->pos = end;
    } while (!result.unk4 && end != -1);
}

// From src/ThirdParty_Scaleform/0x009DC280_FUN_009DC280.cpp
// FUNCTION: 0x009DC280
void FUN_009DC280::Copy(Output *out)
{
    out->words[0] = values[0];
    out->words[1] = values[1];
    out->words[2] = values[2];
    out->words[3] = values[3];
    out->words[4] = values[4];
    out->words[5] = values[5];
    out->words[6] = values[6];
    out->words[7] = values[7];
    out->words[8] = values[8];
    out->tail = tail;
}

// From src/ThirdParty_Scaleform/0x009DC2D0_FUN_009DC2D0.cpp
// FUNCTION: 0x009DC2D0
void Cursor::FUN_009DC2D0(int unused)
{
    if (!FUN_009DC020(this))
        FUN_009DC0B0(this);
}

// FUNCTION: 0x009DC2F0
void GFxTextHighlighterPosIterator::InitCurDesc()
{
    if (!IsFinished())
    {
        GFxTextHighlightDesc desc;
        for (UPInt i = 0, n = pManager->Highlighters.size(); i < n; ++i)
        {
            const GFxTextHighlightDesc &highlighter = pManager->Highlighters[i];
            if (highlighter.ContainsIndex(CurGlyphIndex))
                desc.Info.Append(highlighter.Info);
        }
        CurDesc = desc;
        CurDesc.GlyphNum = 1;
    }
    else
    {
        CurDesc.Info.Flags = 0;
        CurDesc.GlyphNum = 0;
    }
    CurDesc.GlyphIndex = CurGlyphIndex;
    CurDesc.Id = 0;
}

// FUNCTION: 0x009DC3F0
void GFxTextHighlighterPosIterator::operator+=(UPInt amount)
{
    if (!IsFinished() && amount > 0)
    {
        CurGlyphIndex += amount;
        InitCurDesc();
    }
}

// From src/ThirdParty_Scaleform/0x009DC410_FUN_009DC410.cpp
// FUNCTION: 0x009DC410
FUN_009DC410 *FUN_009DC410::FUN_009DC410_fn(int a, int b, int c)
{
    unk00 = a;
    unk04 = b;
    unk08 = 0;
    unk0C = -1;
    unk14 = -1;
    unk10 = 0;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk30 = 0;
    unk34 = c;
    FUN_009DC0B0(this);
    return this;
}

// FUNCTION: 0x009DC460
GFxTextHighlighterPosIterator::GFxTextHighlighterPosIterator(const GFxTextHighlighter *pmanager, UPInt startPos,
                                                             UPInt len)
    : pManager(pmanager), CurGlyphIndex(startPos), NumGlyphs(len)
{
    InitCurDesc();
}

// FUNCTION: 0x009DC4A0
GFxTextHighlighterPosIterator GFxTextHighlighter::GetPosIterator(UPInt startPos, UPInt len) const
{
    return GFxTextHighlighterPosIterator(this, startPos, len);
}
