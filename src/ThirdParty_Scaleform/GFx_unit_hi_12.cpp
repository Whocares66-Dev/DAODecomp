struct Handle
{
    int unk0;
    void *unk4;
    int unk8;
    bool FUN_009A9C50(const Handle &);
};
struct Entry
{
    int unk0;
    union {
        Handle unk4;
        struct
        {
            int pad4;
            int pad8;
            unsigned unkC;
        };
    };
    int unk10;
};
struct Data
{
    int unk0;
    volatile unsigned unk4;
    Entry entries[1];
};
static struct
{
    Data *data;
    // Searches a chained bucket for a matching handle.
    // From src/ThirdParty_Scaleform/0x009AA900_FUN_009AA900.cpp
    // FUNCTION: 0x009AA900
    unsigned FUN_009AA900(const Handle &key, unsigned index)
    {
        Data *d = data;
        Entry *e = &d->entries[index];
        unsigned current = index;
        if (e->unk0 != -2 && (d->unk4 & e->unkC) == index)
        {
            do
            {
                if ((d->unk4 & e->unkC) == index && e->unk4.FUN_009A9C50(key))
                    return current;
                current = e->unk0;
                if (current == -1)
                    break;
                d = data;
                e = &d->entries[current];
            } while (true);
        }
        return -1;
    }

} table;
unsigned invoke(const Handle &key, unsigned index)
{
    return table.FUN_009AA900(key, index);
}

#include "gfx/GArray.h"
#include "gfx/GMemory.h"
#include <stddef.h>
struct Log;
struct Value
{
    int FUN_00983120(Log *);
};
Value *__fastcall FUN_00982A50(Value *, void *, const Value *);
struct RefCounted
{
};
struct FUN_009B5D70
{
    int unk0;
    FUN_009B5D70(RefCounted *);
    void FUN_009B5D80();
};
bool __fastcall FUN_009B6520(int);
struct TypeInfo
{
    virtual void f0();
    virtual void f1();
    virtual int f2();
};
struct Object : RefCounted
{
    char pad[0x10];
    TypeInfo type;
    char pad1[0x20];
    GArrayDataBase<Value *> values;
    void FUN_009B67F0(int);
    void FUN_009B6E70(Log *, Value *);
};
// Adds a value or copies the elements of an array value.
// From src/ThirdParty_Scaleform/0x009B6E70_FUN_009B6E70.cpp
// FUNCTION: 0x009B6E70
void Object::FUN_009B6E70(Log *log, Value *value)
{
    FUN_009B5D70 guard(this);
    if (FUN_009B6520((int)this))
    {
        guard.FUN_009B5D80();
        return;
    }
    Object *other = (Object *)value->FUN_00983120(log);
    if (other && other->type.f2() == 7)
    {
        if (other->values.Size)
        {
            unsigned start = values.Size;
            FUN_009B67F0(start + other->values.Size);
            for (unsigned i = 0; i < other->values.Size; ++i)
            {
                Value *p = (Value *)GMemory::Alloc(16);
                p = p ? ((Value * (__thiscall *)(Value *, const Value *)) FUN_00982A50)(p, other->values[i]) : 0;
                values.Data[start + i] = p;
            }
        }
    }
    else
    {
        Value *p = (Value *)GMemory::Alloc(16);
        p = p ? ((Value * (__thiscall *)(Value *, const Value *)) FUN_00982A50)(p, value) : 0;
        values.PushBack(p);
    }
    guard.FUN_009B5D80();
}

#include <string.h>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct Item;
struct ItemOps
{
    void(__thiscall *first)(Item *);
    void(__fastcall *second)(Item *, int);
};
struct Item
{
    int unk0, unk4;
    ItemOps *unk8;
};
struct Result
{
    Item *unk0;
    int unk4;
    float unk8, unkC, unk10, unk14;
    short unk18;
    char unk1A, unk1B;
};
struct GASEnvironment;
struct ScaleformTarget
{
    Item **FUN_009AE9F0(Item **);
    void FUN_009533A0(Result *);
    void FUN_00952810(Result *);
    void FUN_00952940(short, int, bool *, Result *);
};

struct GASEnvironment;
struct TextRef;
struct GASValue
{
    unsigned char type;
    void FUN_00983360();
    Item *FUN_00982CA0(GASEnvironment *);
    void FUN_00983EA0(Item *);
    TextRef *FUN_00983980(TextRef *, GASEnvironment *, int) const;
};
struct RefObj
{
    const char *unk0;
    int unk4, unk8, unkC;
    void FUN_009802B0();
    __forceinline int *Decrement()
    {
        --unkC;
        _ReadWriteBarrier();
        return &unkC;
    }
};
struct TextRef
{
    RefObj *value;
    bool FUN_0091F920(const char *);
};
__declspec(noinline) bool TextRef::FUN_0091F920(const char *other)
{
    return strcmp(value->unk0, other) == 0;
}
ScaleformTarget *__fastcall FUN_00930D10(GASEnvironment *);
struct State
{
    int unk0;
    GASValue *value;
    int pad[4];
    GASEnvironment *env;
    int count;
    GASValue *FUN_00983430(unsigned);
};
