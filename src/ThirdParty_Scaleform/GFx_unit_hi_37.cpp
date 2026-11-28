#include <intrin.h>
#include "GASFnCall.h" // verified class header (tools/adopt.py)
struct Item;
// A reference-counted character: slot 45 of its vftable answers whether it can
// take focus.
struct Item : GRefCountBaseImpl
{
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual bool isFocusable();
};
struct RefObj
{
    int pad[3];
    int count;
    void FUN_009802B0();
};
struct Context
{
    void FUN_009535A0(Item *);
};
struct GASEnvironment2
{
    bool FUN_0093D340(void *, int, int);
};
struct GASSelectionCtorFunction
{
    static void setFocus(GASFnCall *);
};
struct TextRef
{
    int *text;
    GASValue *value;
    int a, b, c, d;
};
Context *__fastcall FUN_00930D10(GASEnvironment2 *);
GASValue *__fastcall FUN_00983430(GASFnCall *, void *, unsigned);
void __fastcall FUN_00983360(GASValue *);
int *__fastcall FUN_00983980(GASValue *, void *, RefObj **, GASEnvironment2 *, int);
Item *__fastcall FUN_00982CA0(GASValue *, void *, GASEnvironment2 *);
struct ValueStorage
{
    int words[4];
};
__declspec(nothrow) __forceinline void ApplyFocus(GASFnCall *args, Item *item)
{
    GASValue *result;
    if (item)
    {
        if (item->isFocusable())
        {
            FUN_00930D10(((GASEnvironment2 *)args->unk18))->FUN_009535A0(item);
            result = ((GASValue *)args->unk04);
            FUN_00983360(result);
            result->type = 2;
            *(unsigned char *)&result->pad[3] = 1;
        }
    }
    else
    {
        FUN_00930D10(((GASEnvironment2 *)args->unk18))->FUN_009535A0(0);
        result = ((GASValue *)args->unk04);
        FUN_00983360(result);
        result->type = 2;
        *(unsigned char *)&result->pad[3] = 1;
    }
}
__declspec(nothrow) __forceinline Item *ResolveFocus(GASFnCall *args)
{
    Item *item = 0;
    if (((GASValue * (__thiscall *)(GASFnCall *, unsigned)) FUN_00983430)(args, 0)->type == 5)
    {
        RefObj *ref;
        ValueStorage storage;
        GASValue &value = *(GASValue *)&storage;
        value.type = 0;
        TextRef text;
        text.text = ((int *(__thiscall *)(GASValue *, RefObj **, GASEnvironment2 *, int))FUN_00983980)(
            ((GASValue * (__thiscall *)(GASFnCall *, unsigned)) FUN_00983430)(args, 0), &ref,
            ((GASEnvironment2 *)args->unk18), -1);
        text.value = &value;
        text.a = 0;
        text.b = 0;
        text.c = 0;
        text.d = 0;
        bool found = ((GASEnvironment2 *)args->unk18)->FUN_0093D340(&text, 0, 0);
        RefObj *tmp = ref;
        int *count = &tmp->count;
        --*count;
        _ReadWriteBarrier();
        if (*count == 0)
            tmp->FUN_009802B0();
        if (found && value.type == 7)
        {
            item = ((Item * (__thiscall *)(GASValue *, GASEnvironment2 *))
                        FUN_00982CA0)(&value, ((GASEnvironment2 *)args->unk18));
            if (item)
                item->AddRef();
        }
        if (value.type >= 5)
            FUN_00983360(&value);
    }
    else
    {
        item = ((Item * (__thiscall *)(GASValue *, GASEnvironment2 *))
                    FUN_00982CA0)(((GASValue * (__thiscall *)(GASFnCall *, unsigned)) FUN_00983430)(args, 0),
                                  ((GASEnvironment2 *)args->unk18));
        if (item)
            item->AddRef();
    }
    return item;
}
// From src/ThirdParty_Scaleform/0x009BE500_GASSelectionCtorFunction_setFocus.cpp
// FUNCTION: 0x009BE500
void GASSelectionCtorFunction::setFocus(GASFnCall *args)
{
    GASValue *result = ((GASValue *)args->unk04);
    FUN_00983360(result);
    result->type = 2;
    *(unsigned char *)&result->pad[3] = 0;
    if (args->unk1C >= 1 && ((GASEnvironment2 *)args->unk18))
    {
        GPtr<Item> holder;
        holder.GetRawRef() = ResolveFocus(args);
        Item *item = holder.GetPtr();
        ApplyFocus(args, item);
    }
}

#include <string.h>
#include <new>
struct Value
{
    int a, b, c;
    Value(const Value &x)
    {
        memcpy((void *)this, &x, sizeof(Value));
    }
};
struct Entry
{
    int next;
    unsigned hash;
    Value value;
};
struct TableData
{
    unsigned count, mask;
    Entry entries[1];
};
struct Table
{
    TableData *data;
    void FUN_009D8420(unsigned);
    void FUN_009D7F40(const Value *, unsigned);
};
// Inserts a three-word value into a chained hash table.
// From src/ThirdParty_Scaleform/0x009D7F40_FUN_009D7F40.cpp
// FUNCTION: 0x009D7F40
void Table::FUN_009D7F40(const Value *value, unsigned hash)
{
    TableData *t = data;
    if (!t)
        FUN_009D8420(8);
    else if (t->count * 5 > (*(volatile unsigned *)&t->mask) * 4 + 4)
        FUN_009D8420(t->mask * 2 + 2);
    t = data;
    unsigned index = *(volatile unsigned *)&hash;
    index &= t->mask;
    ++t->count;
    t = data;
    Entry *e = &t->entries[index];
    int next = e->next;
    if (next == -2)
    {
        e->next = -1;
        e->value = *value;
        e->hash = index;
        return;
    }
    unsigned freeIndex = index;
    do
    {
        freeIndex = (freeIndex + 1) & t->mask;
    } while (t->entries[freeIndex].next != -2);
    unsigned oldHash = e->hash;
    Entry *dst = &t->entries[freeIndex];
    if (oldHash == index)
    {
        new (dst) Entry(*e);
        e->value = *value;
        e->next = freeIndex;
        e->hash = index;
        return;
    }
    {
        Entry *prev = &t->entries[oldHash];
        while (prev->next != index)
        {
            unsigned n = prev->next;
            prev = &t->entries[n];
        }
        new (dst) Entry(*e);
        prev->next = freeIndex;
        e->value = *value;
        e->next = -1;
        e->hash = index;
        return;
    }
}
