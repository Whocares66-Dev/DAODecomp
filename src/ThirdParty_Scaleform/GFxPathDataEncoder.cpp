// The original translation unit of the object 0x00000000..0xFFFFFFFF (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxPathDataStorage.h"

template __declspec(noinline) void GPodBVector<UByte, 12>::push_back(const UByte &);

typedef GFxPathDataEncoder<GPodBVector<UByte, 12> > FontPathEncoder;

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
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

struct GFxShapeWithStyles
{
    char pad0[0x68];
    Array lineStyles;
};

struct GFxDrawingContext
{
    char pad0[0x10];
    GFxShapeWithStyles *shape;
    char pad14[8];
    unsigned lineStyleIndex;
    char pad20[0x54];
    GFxLineStyle lineStyle;
    char pad8c;
    char dirty;

    void FUN_009DB990(float width, int color, bool hinting, unsigned scaleFlags, unsigned capFlags, unsigned joinFlags,
                      float miterLimit);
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

// FUNCTION: 0x009D8820 GPodBVector<unsigned char,12>::add

// From src/ThirdParty_Scaleform/0x009D8860_FUN_009D8860.cpp
// FUNCTION: 0x009D8860
void ByteWriter::Write16(unsigned int value)
{
    ChunkedByteBuffer *buffer = unk0;
    unsigned int page = buffer->unk0 >> 12;
    if (page >= buffer->unk4)
        buffer->FUN_009D79A0(page);
    ((unsigned char *)buffer->unkC[page])[buffer->unk0 & 0xfff] = (unsigned char)value;
    buffer->unk0++;
    unsigned char second = (unsigned char)(value >> 8);
    buffer = unk0;
    page = buffer->unk0 >> 12;
    if (page >= buffer->unk4)
        buffer->FUN_009D79A0(page);
    ((unsigned char *)buffer->unkC[page])[buffer->unk0 & 0xfff] = second;
    buffer->unk0++;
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

// FUNCTION: 0x009D88D0
template <> void FontPathEncoder::WriteUInt32fixlen(UInt32 value)
{
    Data->add(static_cast<UByte>(value));
    Data->add(static_cast<UByte>(value >> 8));
    Data->add(static_cast<UByte>(value >> 16));
    Data->add(static_cast<UByte>(value >> 24));
}

// FUNCTION: 0x009D89B0
template <> void FontPathEncoder::WriteSInt16fixlen(SInt value)
{
    Data->add(static_cast<UByte>(value));
    Data->add(static_cast<UByte>(value >> 8));
}

// Writes an unsigned value of up to 15 bits in one or two bytes.
// FUNCTION: 0x009D8A20
template <> UInt FontPathEncoder::WriteUInt15(UInt value)
{
    if (value <= 0x7f)
    {
        Data->add(static_cast<UByte>(value << 1));
        return 1;
    }
    Data->add(static_cast<UByte>((value << 1) | 1));
    Data->add(static_cast<UByte>(value >> 7));
    return 2;
}

// FUNCTION: 0x009D8AD0
template <> UInt FontPathEncoder::WriteUInt30(UInt value)
{
    if (value <= 0x3f)
    {
        Data->add(static_cast<UByte>(value << 2));
        return 1;
    }
    if (value <= 0x3fff)
    {
        Data->add(static_cast<UByte>((value << 2) | 1));
        Data->add(static_cast<UByte>(value >> 6));
        return 2;
    }
    if (value <= 0x3fffff)
    {
        Data->push_back(static_cast<UByte>((value << 2) | 2));
        Data->push_back(static_cast<UByte>(value >> 6));
        Data->push_back(static_cast<UByte>(value >> 14));
        return 3;
    }
    Data->push_back(static_cast<UByte>((value << 2) | 3));
    Data->push_back(static_cast<UByte>(value >> 6));
    Data->push_back(static_cast<UByte>(value >> 14));
    Data->push_back(static_cast<UByte>(value >> 22));
    return 4;
}

// FUNCTION: 0x009D8C50
template <> UInt FontPathEncoder::WriteSInt30(SInt value)
{
    if (static_cast<UInt>(value) + 64 <= 127)
    {
        Data->add(static_cast<UByte>(static_cast<UInt>(value) << 1));
        return 1;
    }
    Data->add(static_cast<UByte>((static_cast<UInt>(value) << 1) | 1));
    Data->add(static_cast<UByte>(value >> 7));
    return 2;
}

// FUNCTION: 0x009D8D00
template <> UInt FontPathEncoder::WriteHLine(SInt value)
{
    if (static_cast<UInt>(value) + 0x800 <= 0xfff)
    {
        Data->add(static_cast<UByte>((static_cast<UInt>(value) << 4) | 0));
        Data->add(static_cast<UByte>(value >> 4));
        return 2;
    }
    Data->add(static_cast<UByte>((static_cast<UInt>(value) << 4) | 1));
    Data->add(static_cast<UByte>(value >> 4));
    Data->add(static_cast<UByte>(value >> 12));
    return 3;
}

// FUNCTION: 0x009D8E20
template <> UInt FontPathEncoder::WriteVLine(SInt value)
{
    if (static_cast<UInt>(value) + 0x800 <= 0xfff)
    {
        Data->add(static_cast<UByte>((static_cast<UInt>(value) << 4) | 2));
        Data->add(static_cast<UByte>(value >> 4));
        return 2;
    }
    Data->add(static_cast<UByte>((static_cast<UInt>(value) << 4) | 3));
    Data->add(static_cast<UByte>(value >> 4));
    Data->add(static_cast<UByte>(value >> 12));
    return 3;
}

// FUNCTION: 0x009D8F50
template <> UInt FontPathEncoder::WriteLine(SInt x, SInt y)
{
    if (static_cast<UInt>(x) + 32 <= 63 && static_cast<UInt>(y) + 32 <= 63)
    {
        Data->push_back(static_cast<UByte>((static_cast<UInt>(x) << 4) | 4));
        Data->push_back(static_cast<UByte>(((x >> 4) & 3) | (static_cast<UInt>(y) << 2)));
        return 2;
    }
    if (static_cast<UInt>(x) + 512 <= 1023 && static_cast<UInt>(y) + 512 <= 1023)
    {
        Data->push_back(static_cast<UByte>((static_cast<UInt>(x) << 4) | 5));
        Data->push_back(static_cast<UByte>(((x >> 4) & 63) | (static_cast<UInt>(y) << 6)));
        Data->push_back(static_cast<UByte>(y >> 2));
        return 3;
    }
    if (static_cast<UInt>(x) + 8192 <= 16383 && static_cast<UInt>(y) + 8192 <= 16383)
    {
        Data->push_back(static_cast<UByte>((static_cast<UInt>(x) << 4) | 6));
        Data->push_back(static_cast<UByte>(x >> 4));
        Data->push_back(static_cast<UByte>(((x >> 12) & 3) | (static_cast<UInt>(y) << 2)));
        Data->push_back(static_cast<UByte>(y >> 6));
        return 4;
    }
    Data->add(static_cast<UByte>((static_cast<UInt>(x) << 4) | 7));
    Data->add(static_cast<UByte>(x >> 4));
    Data->add(static_cast<UByte>(((x >> 12) & 63) | (static_cast<UInt>(y) << 6)));
    Data->add(static_cast<UByte>(y >> 2));
    Data->add(static_cast<UByte>(y >> 10));
    return 5;
}
