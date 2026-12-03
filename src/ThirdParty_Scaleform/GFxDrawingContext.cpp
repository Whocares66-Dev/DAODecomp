// The original translation unit of the object 0x00000000..0xFFFFFFFF (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxDrawingContext.h"
#include "gfx/GFxDisplayContext.h"
// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GMemory.h"
#include <math.h>
#include "GFxFontCompactor.h" // verified class header (tools/adopt.py)
#include "GRenderer.h"        // verified class header (tools/adopt.py)
#include "GFxLineStyle.h"     // verified class header (tools/adopt.py)

struct Value
{
    int unk0;
    unsigned unk4;
    int unk8;
};

struct Entry
{
    int next;
    unsigned hash;
    Value value;
};

struct TableData
{
    unsigned count;
    unsigned mask;
    Entry entries[1];
};

struct Table
{
    TableData *data;
    void FUN_009D7F40(const Value *value, unsigned hash);
    void FUN_009D8420(unsigned requested);
};

void __fastcall FUN_009D78F0(Table *table);

__forceinline void Initialize(Table &table, unsigned capacity)
{
    table.data = static_cast<TableData *>(GMemory::Alloc(8 + capacity * sizeof(Entry)));
    table.data->count = 0;
    table.data->mask = capacity - 1;
    if (capacity > 0U)
    {
        unsigned i = 0;
        do
        {
            table.data->entries[i++].next = -2;
        } while (--capacity);
    }
}

__forceinline void Transfer(Table &table, const Value &value)
{
    table.FUN_009D7F40(&value, value.unk4);
}

// Reallocates the hash table and reinserts each occupied entry.

struct ChunkedByteBuffer
{
    unsigned int unk0;
    unsigned int unk4;
    unsigned int unk8;
    void **unkC;
    unsigned int unk10;
    void FUN_009D79A0(unsigned int index);
};

struct ByteWriter
{
    ChunkedByteBuffer *unk0;
    void Write16(unsigned int value);
};

// Writes a 16-bit value as two low-to-high bytes.

struct GFxHashNode
{
    void FUN_009D83A0(const unsigned short *text);
};

struct DAOHashTable
{
    int unk0;
    unsigned mask;
};

class DAOHashOwner
{
  public:
    DAOHashTable *table;
    int FUN_009D83D0(const unsigned char *key);
    __forceinline const unsigned short *Find(const unsigned short &key)
    {
        int i = FUN_009D83D0((const unsigned char *)&key);
        if (i < 0)
            return 0;
        return (const unsigned short *)((char *)table + 16 + i * 12);
    }
};

// Stores a value in a segmented array and adds it to the lookup if absent.

struct Ref;

struct Ops
{
    void(__fastcall *addRef)(Ref *);
    void(__fastcall *release)(Ref *, int);
};

struct Ref
{
    int unk0, unk4;
    Ops *unk8;
    int pad[3];
    int key;
};

struct Pair
{
    int unk0;
    Ref *unk4;
    Pair()
    {
    }
    Pair(const Pair &);
};

Pair *__fastcall FUN_009DB160(Pair *, void *, const Pair *);

__forceinline void swapPairs(Pair &a, Pair &b)
{
    Pair temp;
    temp.unk0 = a.unk0;
    if (a.unk4)
        a.unk4->unk8->addRef(a.unk4);
    temp.unk4 = a.unk4;
    a.unk0 = b.unk0;
    if (b.unk4)
        b.unk4->unk8->addRef(b.unk4);
    if (a.unk4)
        a.unk4->unk8->release(a.unk4, 0);
    a.unk4 = b.unk4;
    b.unk0 = temp.unk0;
    if (temp.unk4)
        temp.unk4->unk8->addRef(temp.unk4);
    if (b.unk4)
        b.unk4->unk8->release(b.unk4, 0);
    b.unk4 = temp.unk4;
    if (temp.unk4)
        temp.unk4->unk8->release(temp.unk4, 0);
}

struct Container
{
    Pair *entries;
    int count;
    int FUN_009DAC30(int);
    int FUN_009DABB0(int);
    void FUN_009DB1A0(int);
    void FUN_009DB200(unsigned, const Pair *);
    bool FUN_009DB280(int, int);
};

// Moves or swaps an entry to a new key.

struct GFxFile
{
    void FUN_0094C2B0(int a, int b, int c, int d);
};

struct FUN_009DB7E0_this
{
    int pad[5];
    GFxFile file;
    unsigned char pad2[0x79];
    void FUN_009DB7E0(float a, float b, float c, float d);
};

struct Inner
{
    int pad[27];
    int unk6C;
};

struct State
{
    int pad0[4];
    Inner *unk10;
    int pad14[2];
    int unk1C;
};

// Checks whether the pointed-to object is inactive or missing.

struct InnerState
{
    int pad[11];
    unsigned char flags;
};

struct OuterState
{
    int pad[4];
    InnerState *state;
    void SetEnabled(bool enabled);
};

struct Array
{
    GFxLineStyle *data;
    unsigned size;

    void FUN_00947970(unsigned newSize);

    __forceinline void Append(GFxLineStyle *style)
    {
        unsigned newSize = size + 1;
        FUN_00947970(newSize);
        data[newSize - 1] = *style;
    }
};



// Sets the current line style, appends it to the shape, and records its
// one-based index.

template <class T> struct GRect;

struct Interface
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5(GRect<float> *out);
};

struct Object
{
    char pad[0x10];
    Interface *unk10;
    bool FUN_009DBC80(bool);
    void FUN_009DBD10(GRect<float> *out);
};

// Flushes pending state, then forwards the bounds output to virtual slot 0x14
// on the object at +0x10.

// FUNCTION: 0x00947A50 std::garray<GFxPathPacker::Edge>::resize_impl

// FUNCTION: 0x009DB760
void GFxDrawingContext::SetNoLine()
{
    PathPacker.SetLine(0);
    FreshLineStyle = false;
}

// Clears both fill styles on the drawing context's path packer.
// FUNCTION: 0x009DB770
void GFxDrawingContext::SetNoFill()
{
    PathPacker.SetFill0(0);
    PathPacker.SetFill1(0);
}

// FUNCTION: 0x009DB780
void GFxDrawingContext::MoveTo(Float x, Float y)
{
    PathPacker.SetMoveTo(SInt(x), SInt(y));
}

// FUNCTION: 0x009DB7B0
void GFxDrawingContext::LineTo(Float x, Float y)
{
    SInt iy = SInt(y);
    SInt ix = SInt(x);
    PathPacker.LineToAbs(ix, iy);
    FreshLineStyle = false;
}

// FUNCTION: 0x009DB7E0
void GFxDrawingContext::CurveTo(Float cx, Float cy, Float ax, Float ay)
{
    SInt icx = SInt(cx);
    SInt icy = SInt(cy);
    SInt iax = SInt(ax);
    SInt iay = SInt(ay);
    PathPacker.CurveToAbs(icx, icy, iax, iay);
    FreshLineStyle = false;
}

// Resets the path packer and starts over with a fresh, empty shape.
// FUNCTION: 0x009DB820
void GFxDrawingContext::Clear()
{
    PathPacker.Reset();
    Shapes = *new GFxShapeWithStyles(0x1fe2);
    NewShapeFlag = false;
}

// FUNCTION: 0x009DB870
bool GFxDrawingContext::SameLineStyle(Float lineWidth, UInt rgba, bool hinting, GFxLineStyle::LineStyle scaling,
                                      GFxLineStyle::LineStyle caps, GFxLineStyle::LineStyle joins,
                                      Float miterLimit) const
{
    if (Shapes->LineStyles.size() == 0)
        return false;
    if (PathPacker.GetLine() == 0)
        return false;
    GFxLineStyle &style = Shapes->LineStyles[Shapes->LineStyles.size() - 1];
    if (style.HasComplexFill())
        return false;
    return style.GetColor().Raw == rgba && style.GetWidth() == UInt(lineWidth) && style.GetStrokeHinting() == hinting &&
           (style.GetStyle() & GFxLineStyle::LineScaling_Mask) == UInt(scaling) &&
           (style.GetStyle() & GFxLineStyle::LineCap_Mask) == UInt(caps) &&
           (style.GetStyle() & GFxLineStyle::LineJoin_Mask) == UInt(joins) && style.GetMiterSize() == miterLimit;
}

// FUNCTION: 0x009DB930
bool GFxDrawingContext::HasNoLine() const
{
    return Shapes->LineStyles.size() == 0 || PathPacker.GetLine() == 0;
}

// From src/ThirdParty_Scaleform/0x009DB950_FUN_009DB950.cpp
// FUNCTION: 0x009DB950
void OuterState::SetEnabled(bool enabled)
{
    if (enabled)
        state->flags |= 8;
    else
        state->flags &= 0xf7;
}

// From src/ThirdParty_Scaleform/0x009DB970_FUN_009DB970.cpp

class Mid
{
  public:
    char pad[0x28];
    int flag;
    void FUN_00946330(void *a, void *b);
};

class Outer
{
  public:
    char pad[0x10];
    char *p;
    Mid m;
    void FUN_009DB970();
};

// FUNCTION: 0x009DB970
void Outer::FUN_009DB970()
{
    char *q = p;
    Mid *mid = &m;
    if (mid->flag != 0)
    {
        mid->FUN_00946330(q + 0x30, q + 0x3c);
    }
}

// FUNCTION: 0x009DB990
void GFxDrawingContext::SetLineStyle(Float width, UInt rgba, bool hinting, GFxLineStyle::LineStyle scaling,
                                     GFxLineStyle::LineStyle caps, GFxLineStyle::LineStyle joins, Float miterLimit)
{
    LineStyle.SetWidth(static_cast<UInt16>(width));
    LineStyle.SetColor(GColor(rgba));
    LineStyle.SetHinting(hinting);
    LineStyle.SetScaling(scaling);
    LineStyle.SetCaps(caps);
    LineStyle.SetJoin(joins);
    LineStyle.SetMiterSize(miterLimit);

    GFxShapeWithStyles *shape = Shapes;
    shape->LineStyles.push_back(LineStyle);
    PathPacker.SetLine(shape->LineStyles.size());
    FreshLineStyle = true;
}

// FUNCTION: 0x009DBA80
GFxFillStyle *GFxDrawingContext::SetNewFill()
{
    FillStyle.SetFillType(GFxFill_Solid);
    FillStyle.SetColor(0);
    GFxShapeWithStyles *shape = Shapes;
    shape->FillStyles.push_back(FillStyle);
    PathPacker.SetFill0(shape->FillStyles.size());
    PathPacker.SetFill1(0);
    return &Shapes->FillStyles[Shapes->FillStyles.size() - 1];
}

// Makes sure the current line style is in the shape, then gives it a complex fill.
// FUNCTION: 0x009DBAF0
GFxFillStyle *GFxDrawingContext::CreateLineComplexFill()
{
    if (!FreshLineStyle)
    {
        GFxShapeWithStyles *shape = Shapes;
        shape->LineStyles.push_back(LineStyle);
        PathPacker.SetLine(shape->LineStyles.size());
    }
    return Shapes->LineStyles[Shapes->LineStyles.size() - 1].CreateComplexFill();
}

// FUNCTION: 0x009DBB50
void GFxDrawingContext::SetFill(UInt rgba)
{
    FillStyle.SetFillType(GFxFill_Solid);
    FillStyle.SetColor(rgba);
    GFxShapeWithStyles *shape = Shapes;
    shape->FillStyles.push_back(FillStyle);
    PathPacker.SetFill0(shape->FillStyles.size());
    PathPacker.SetFill1(0);
}

// FUNCTION: 0x009DBBB0
void GFxDrawingContext::SetBitmapFill(GFxFillType fillType, GFxImageResource *pimageRes, const Matrix &mtx)
{
    GFxFillStyle *fill = SetNewFill();
    if (fill)
        fill->SetImageFill(fillType, pimageRes, mtx);
}

// FUNCTION: 0x009DBBD0
GFxDrawingContext::GFxDrawingContext()
    : Shapes(*new GFxShapeWithStyles(0x1fe2)), NewShapeFlag(false), FreshLineStyle(false)
{
}

// FUNCTION: 0x009DBC30
void GFxShapeNoStyles::StartNewShape()
{
    GFxPathPacker p;
    p.SetNewShape();
    p.Pack(&PathAllocator, &Paths);
}

// FUNCTION: 0x009DBC80
bool GFxDrawingContext::AcquirePath(bool newShapeFlag)
{
    if (!PathPacker.IsEmpty())
    {
        if (PathPacker.GetFill0() != 0)
            PathPacker.ClosePath();
        if (NewShapeFlag)
            Shapes->StartNewShape();
        Shapes->AddPath(&PathPacker);
        Shapes->ResetCache();
        Shapes->SetValidBoundsFlag(false);
        PathPacker.ResetEdges();
        PathPacker.SetMoveToLastVertex();
        NewShapeFlag = newShapeFlag;
        return true;
    }
    return false;
}

// FUNCTION: 0x009DBD10
void GFxDrawingContext::ComputeBound(GRectF *pRect) const
{
    const_cast<GFxDrawingContext *>(this)->AcquirePath(true);
    Shapes->ComputeBound(pRect);
}

// FUNCTION: 0x009DBD30
void GFxDrawingContext::Display(GFxDisplayContext &context, const Matrix &matrix, const Cxform &cxform, BlendType blend,
                                bool edgeAADisabled)
{
    AcquirePath(false);
    if (Shapes->HasStyles())
    {
        GFxShapeBase *shape = Shapes;
        if (!(shape->Flags2C & GFxShapeBase::Flags_ValidBounds))
        {
            GRectF bounds;
            shape->ComputeBound(&bounds);
            Shapes->Bound = bounds;
            Shapes->SetValidBoundsFlag();
        }

        GFxDisplayParams params(context, matrix, cxform, blend);
        Shapes->vf12_009445C0(&params);
        Shapes->Display(params, edgeAADisabled, NULL);
    }
}

// FUNCTION: 0x009DBE40
bool GFxDrawingContext::DefPointTestLocal(const GPointF &pt, bool testShape, const GFxCharacter *pinst) const
{
    const_cast<GFxDrawingContext *>(this)->AcquirePath(true);
    return Shapes->PointTestLocal(pt, testShape, pinst);
}
