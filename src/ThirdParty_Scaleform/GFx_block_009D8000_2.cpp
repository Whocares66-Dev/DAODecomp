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

class GFxCharacter
{
  public:
    virtual ~GFxCharacter();
    virtual void vf04();
    virtual void vf08();
    virtual char vf0C();
    virtual int vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void GetTopMostMouseEntity();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60(int *);
    virtual void vf64();
    virtual void vf68();
    virtual void OnEvent();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void PropagateMouseEvent();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual char vf98();
    int pad4[5];
    int unk18;
    int pad1C[19];
    unsigned short unk68;
    unsigned char unk6A;
};

void __fastcall FUN_009D69C0(int *, void *, int *);
void __fastcall FUN_009D6A40(int *);
// Renders display-list characters, applying clip masks and per-character blend
// modes.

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

// From src/ThirdParty_Scaleform/0x009D8420_FUN_009D8420.cpp
// FUNCTION: 0x009D8420
void Table::FUN_009D8420(unsigned requested)
{
    if (requested <= 0U)
    {
        FUN_009D78F0(this);
        return;
    }

    unsigned capacity;
    if (requested < 8)
    {
        capacity = 8;
    }
    else
    {
        float exponent = static_cast<float>(log(static_cast<float>(requested - 1)));
        exponent = static_cast<float>(exponent / 0.6931471824645996);
        exponent = static_cast<float>(exponent + 1.0);
        capacity = 1U << static_cast<unsigned>(exponent);
    }

    Table replacement = {0};
    Initialize(replacement, capacity);
    if (data)
    {
        unsigned mask = data->mask;
        for (unsigned i = 0; i <= mask; ++i)
        {
            Entry *entry = &data->entries[i];
            if (entry->next != -2)
            {
                Transfer(replacement, entry->value);
                entry->next = -2;
            }
        }
        GMemory::Free(data);
    }
    data = replacement.data;
}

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

// From src/ThirdParty_Scaleform/0x009DA110_FUN_009DA110.cpp
// FUNCTION: 0x009DA110
void __fastcall FUN_009DA110(GFxFontCompactor *self, void *, unsigned index, unsigned value)
{
    if (index < (unsigned &)self->unk60)
    {
        *(unsigned short *)((char *)((int *&)self->unk6C)[index >> 6] + (index & 0x3f) * 8) = (unsigned short)value;
        DAOHashOwner *owner = (DAOHashOwner *)&self->unk5C;
        if (!owner->Find((unsigned short)value))
        {
            unsigned short key = (unsigned short)value;
            ((GFxHashNode *)owner)->FUN_009D83A0(&key);
        }
    }
}

// From src/ThirdParty_Scaleform/0x009DAEB0_FUN_009DAEB0.cpp
// FUNCTION: 0x009DAEB0
void __fastcall FUN_009DAEB0(int *self, void *, unsigned index)
{
    // The loop index reuses the incoming context pointer's stack slot.
    int *context = (int *)index;
    GRenderer *renderer = *(GRenderer **)(*context + 0x14);
    unsigned maskCount = 0;
    int clipDepth = 0;
    index = 0;
    unsigned count = self[1];
    for (; index < count; ++index)
    {
        GFxCharacter *item = *(GFxCharacter **)(self[0] + index * 8 + 4);
        if (item->vf0C() && !item->vf98() && !(item->unk6A & 2))
        {
            if (maskCount && item->unk18 > clipDepth)
            {
                --maskCount;
                FUN_009D6A40(context);
            }
            if ((unsigned)context[16] > (unsigned)context[17] && !context[15])
            {
                context[15] = 1;
                do
                {
                    if ((unsigned)context[16] <= 64)
                    {
                        // This call supplies the mask mode omitted by the verified
                        // declaration.
                        reinterpret_cast<void(__thiscall **)(GRenderer *, int)>(
                            *reinterpret_cast<void ***>(renderer))[26](renderer, 2);
                        GFxCharacter *entry = (GFxCharacter *)context[context[16] + 17];
                        entry->vf60(context);
                        renderer->EndSubmitMask();
                        context[context[16] + 17] = 0;
                    }
                    --context[16];
                } while ((volatile unsigned &)context[16] > (unsigned)context[17]);
                --context[15];
            }
            if (item->unk68 > 0 && !context[15])
            {
                ((void(__thiscall *)(int *, GFxCharacter *))FUN_009D69C0)(context, item);
                clipDepth = item->unk68;
                ++maskCount;
            }
            else
            {
                renderer->PushBlendMode((GRenderer::BlendType)item->vf10());
                item->vf60(context);
                renderer->PopBlendMode();
            }
        }
    }
    while (maskCount > 0)
    {
        FUN_009D6A40(context);
        --maskCount;
    }
}

// From src/ThirdParty_Scaleform/0x009DB280_FUN_009DB280.cpp
// FUNCTION: 0x009DB280
bool Container::FUN_009DB280(int oldKey, int newKey)
{
    if (oldKey == newKey)
        return true;
    int oldIndex = FUN_009DAC30(oldKey);
    if (oldIndex == -1)
        return false;
    int newIndex = FUN_009DABB0(newKey);
    if (newIndex < count && entries[newIndex].unk4->key == newKey)
    {
        swapPairs(entries[oldIndex], entries[newIndex]);
        if (entries[oldIndex].unk4)
            entries[oldIndex].unk4->key = oldKey;
    }
    else
    {
        Pair temp(entries[oldIndex]);
        FUN_009DB1A0(oldIndex);
        if (oldIndex < newIndex)
            --newIndex;
        FUN_009DB200(newIndex, &temp);
        if (temp.unk4)
            temp.unk4->unk8->release(temp.unk4, 0);
    }
    if (entries[newIndex].unk4)
        entries[newIndex].unk4->key = newKey;
    return true;
}

// From src/ThirdParty_Scaleform/0x009DB930_FUN_009DB930.cpp
// FUNCTION: 0x009DB930
bool __fastcall FUN_009DB930(State *self)
{
    return self->unk10->unk6C == 0 || self->unk1C == 0;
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
// FUNCTION: 0x009DB970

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

void Outer::FUN_009DB970()
{
    char *q = p;
    Mid *mid = &m;
    if (mid->flag != 0)
    {
        mid->FUN_00946330(q + 0x30, q + 0x3c);
    }
}

// From src/ThirdParty_Scaleform/0x009DB990_FUN_009DB990.cpp
// FUNCTION: 0x009DB990
void GFxDrawingContext::FUN_009DB990(float width, int color, bool hinting, unsigned scaleFlags, unsigned capFlags,
                                     unsigned joinFlags, float miterLimit)
{
    lineStyle.SetWidth((UInt16)width);
    lineStyle.SetColor(GColor(color));
    lineStyle.SetHinting(hinting);
    lineStyle.SetScaling((GFxLineStyle::LineStyle)scaleFlags);
    lineStyle.SetCaps((GFxLineStyle::LineStyle)capFlags);
    lineStyle.SetJoin((GFxLineStyle::LineStyle)joinFlags);
    lineStyle.SetMiterSize(miterLimit);

    GFxShapeWithStyles *shape = this->shape;
    shape->lineStyles.Append(&lineStyle);
    lineStyleIndex = shape->lineStyles.size;
    dirty = 1;
}

// From src/ThirdParty_Scaleform/0x009DBD10_FUN_009DBD10.cpp
// FUNCTION: 0x009DBD10
void Object::FUN_009DBD10(GRect<float> *out)
{
    FUN_009DBC80(1);
    unk10->f5(out);
}
