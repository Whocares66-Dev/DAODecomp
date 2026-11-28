#include "gfx/GMemory.h"
#include <windows.h>
#include <math.h>
struct Ref
{
    unsigned unk0;
    int unk4;
    LONG unk8;
    unsigned char text[1];
};
struct Entry
{
    int unk0;
    Ref *unk4;
    int unk8;
    int unkC;
};
struct TableData
{
    unsigned unk0;
    unsigned unk4;
    Entry entries[1];
};
struct Table
{
    TableData *unk0;
    void FUN_009BB700(Ref **, unsigned);
};
unsigned __stdcall FUN_0090F100(const unsigned char *, unsigned, unsigned);
void __fastcall FUN_009AEAE0(TableData **);

struct HashInput
{
    const unsigned char *text;
    unsigned length;
};
__forceinline HashInput GetInput(Ref *r)
{
    HashInput result;
    result.length = r->unk0 & 0x7fffffff;
    result.text = r->text;
    return result;
}
// Resizes a table and rehashes occupied entries.
// From src/ThirdParty_Scaleform/0x009BB290_FUN_009BB290.cpp
// FUNCTION: 0x009BB290
void __fastcall FUN_009BB290(TableData **self, void *, unsigned size)
{
    if (size <= 0)
    {
        FUN_009AEAE0(self);
        return;
    }
    unsigned capacity;
    if (size < 8)
        capacity = 8;
    else
    {
        float value = (float)log((float)(size - 1));
        value = (float)(value / 0.6931471824645996);
        value = (float)(value + 1.0);
        capacity = 1u << (unsigned)value;
    }
    TableData *table = 0;
    table = (TableData *)GMemory::Alloc(capacity * 16 + 8);
    table->unk0 = 0;
    table->unk4 = capacity - 1;
    for (unsigned i = 0; i < capacity; ++i)
        table->entries[i].unk0 = -2;
    if (*self)
    {
        unsigned count = (*self)->unk4 + 1;
        unsigned offset = 0;
        do
        {
            Entry *entry = (Entry *)((char *)(*self)->entries + offset);
            if (entry->unk0 != -2)
            {
                Ref **ref = &entry->unk4;
                Ref *current = *ref;
                HashInput input = GetInput(current);
                unsigned hash = FUN_0090F100(input.text, input.length, 0x1505);
                ((Table *)&table)->FUN_009BB700(ref, hash);
                Ref *p = *ref;
                if (InterlockedExchangeAdd(&p->unk8, -1) - 1 == 0)
                    GMemory::Free(p);
                entry->unk0 = -2;
            }
            offset += 16;
        } while (--count);
        GMemory::Free(*self);
    }
    *self = table;
    table = 0;
    FUN_009AEAE0(&table);
}

#include <string.h>
class TextRef
{
  public:
    const char **text;
    bool FUN_0091F920(const char *);
};
#pragma pack(push, 4)
class Value
{
  public:
    unsigned char type;
    double number;
    int extra;
    void FUN_00983360() throw();
    ~Value() throw()
    {
        if (type >= 5)
            FUN_00983360();
    }
    Value() : type(0)
    {
    }
    Value(double d) : type(3), number(d)
    {
    }
};
#pragma pack(pop)
void __fastcall FUN_00983480(Value *, void *, const Value *) throw();
__forceinline void CopyValue(Value *out, const Value *v)
{
    typedef void(__thiscall * CopyFn)(Value *, const Value *);
    ((CopyFn)FUN_00983480)(out, v);
}
class GASObject
{
  public:
    bool vfunction7(int, TextRef *, Value *);
    int pad[8];
};
class GASColorTransformObject : public GASObject
{
  public:
    float redMultiplier, redOffset, greenMultiplier, greenOffset, blueMultiplier, blueOffset, alphaMultiplier,
        alphaOffset;
    bool FUN_009C7E10(int, TextRef *, Value *);
};
// Reads a color transform property, forwarding other names to GASObject.
// From src/ThirdParty_Scaleform/0x009C7E10_FUN_009C7E10.cpp
// FUNCTION: 0x009C7E10
bool GASColorTransformObject::FUN_009C7E10(int a, TextRef *name, Value *out)
{
    if (!strcmp(*name->text, "redMultiplier"))
    {
        Value v(redMultiplier);
        CopyValue(out, &v);
        return true;
    }
    if (!strcmp(*name->text, "greenMultiplier"))
    {
        Value v(greenMultiplier);
        CopyValue(out, &v);
        return true;
    }
    if (!strcmp(*name->text, "blueMultiplier"))
    {
        Value v(blueMultiplier);
        CopyValue(out, &v);
        return true;
    }
    if (name->FUN_0091F920("alphaMultiplier"))
    {
        Value v(alphaMultiplier);
        CopyValue(out, &v);
        return true;
    }
    if (name->FUN_0091F920("redOffset"))
    {
        Value v(redOffset);
        CopyValue(out, &v);
        return true;
    }
    if (name->FUN_0091F920("greenOffset"))
    {
        Value v(greenOffset);
        CopyValue(out, &v);
        return true;
    }
    if (name->FUN_0091F920("blueOffset"))
    {
        Value v(blueOffset);
        CopyValue(out, &v);
        return true;
    }
    if (name->FUN_0091F920("alphaOffset"))
    {
        Value v(alphaOffset);
        CopyValue(out, &v);
        return true;
    }
    if (name->FUN_0091F920("rgb"))
    {
        Value v1, v2, v3;
        unsigned rgb = ((unsigned char)(int)redOffset << 16) | ((unsigned char)(int)greenOffset << 8) |
                       (unsigned char)(int)blueOffset;
        Value v((double)rgb);
        CopyValue(out, &v);
        return true;
    }
    return GASObject::vfunction7(a, name, out);
}
