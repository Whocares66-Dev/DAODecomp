#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include <intrin.h>
#include <new>

class RefObj
{
  public:
    char pad[12];
    int refs;
    void FUN_009802B0();
};
class RefCountedStringManager
{
  public:
    char pad[0x78];
    int unk78;
    int *FUN_0091FA10(int *, const char *);
};
// Conversion is not declared by the shared value header.
struct GASValueConversion : GASValue
{
    bool FUN_00982F20(RefCountedStringManager *);
};
struct GASButtonObject
{
    char pad[16];
};
class GFxButtonCharacter
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual bool v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual RefCountedStringManager *v22();
    char pad[0x6c];
    GASButtonObject *unk70;
    char pad74[0x18];
    unsigned short unk8C;
    bool FUN_00970820();
};
// Checks tabEnabled when the character's state requires it.

// Scaleform GMemory: static Free (stdcall, one pointer argument).
struct GMemory
{
    static void __stdcall Free(void *ptr);
};

// Frees the chain of blocks linked through +0x9ec, starting at self[0], then
// resets the four words. (Owner class unknown: the function takes its object in
// ecx, so it is a __fastcall helper.)

struct Key
{
    unsigned a;
    unsigned short b;
    unsigned char c, d;

    __forceinline unsigned Hash() const
    {
        return unsigned(d) ^ unsigned(c) ^ unsigned(b) ^ (a >> 6) ^ a;
    }
};

struct Value
{
    Key key;
    unsigned data;
};

struct Entry
{
    int next;
    Value value;

    __forceinline Entry(const Entry &o)
    {
        int oldNext = o.next;
        _ReadWriteBarrier();
        next = oldNext;
        value = o.value;
    }
    __forceinline unsigned Hash() const
    {
        return value.key.Hash();
    }
    __forceinline void SetValue(const Value &v)
    {
        value = v;
    }
};

struct Table
{
    unsigned count, mask;
    Entry entries[1];
};

class ScaleformOwner
{
  public:
    Table *table;
    void FUN_00973660(unsigned);
    void FUN_00973C70(const Value &, unsigned);
};

// Inserts a hashed entry, moving the displaced entry and fixing its chain when
// the home slot is occupied.

// From src/ThirdParty_Scaleform/0x00970820_FUN_00970820.cpp
// FUNCTION: 0x00970820
bool GFxButtonCharacter::FUN_00970820()
{
    if (!v3())
        return false;

    if ((unk8C & 0x60) == 0)
    {
        GASButtonObject *obj = unk70;
        if (obj)
        {
            GASValue value;
            value.type = 0;
            RefCountedStringManager *mgr = v22();
            int *str;
            bool found =
                ((GASObjectInterface *)((char *)obj + 16))
                    ->GetMemberRaw(reinterpret_cast<GASStringContext *>(&mgr->unk78),
                                   *reinterpret_cast<const GASString *>(mgr->FUN_0091FA10((int *)&str, "tabEnabled")),
                                   &value);
            RefObj *ref = (RefObj *)str;
            if (--ref->refs == 0)
                ref->FUN_009802B0();
            if (found)
            {
                bool result = ((GASValueConversion *)&value)->FUN_00982F20(mgr);
                if (value.type >= 5)
                    value.FUN_00983360();
                return result;
            }
            if (value.type >= 5)
                value.FUN_00983360();
        }
        return true;
    }
    return (unsigned short)(unk8C & 0x60) == 0x60;
}

// From src/ThirdParty_Scaleform/0x00973C70_FUN_00973C70.cpp
// FUNCTION: 0x00973C70
void ScaleformOwner::FUN_00973C70(const Value &value, unsigned hash)
{
    if (!table)
    {
        FUN_00973660(8);
    }
    else if (table->count * 5 > table->mask * 4 + 4)
    {
        FUN_00973660(table->mask * 2 + 2);
    }

    Table *initial = table;
    ++((volatile unsigned &)initial->count);
    unsigned index = (volatile unsigned &)hash;
    _ReadWriteBarrier();
    index &= initial->mask;

    Table *t = table;
    Entry *e = &t->entries[index];
    int next = e->next;
    _ReadWriteBarrier();
    if (next == -2)
    {
        e->next = -1;
        e->SetValue(value);
        return;
    }

    unsigned freeIndex = index;
    unsigned mask = (volatile unsigned &)t->mask;
    do
    {
        freeIndex = (freeIndex + 1) & mask;
    } while (t->entries[freeIndex].next != -2);

    Entry *freeEntry = &t->entries[freeIndex];
    if ((e->Hash() & t->mask) == index)
    {
        new (freeEntry) Entry(*e);
        e->SetValue(value);
        e->next = freeIndex;
    }
    else
    {
        Entry *prev = &t->entries[e->Hash() & t->mask];
        while (prev->next != index)
        {
            prev = &t->entries[prev->next];
        }
        new (freeEntry) Entry(*e);
        prev->next = freeIndex;
        e->SetValue(value);
        e->next = -1;
    }
}
