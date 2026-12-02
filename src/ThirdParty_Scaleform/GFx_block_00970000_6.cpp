// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxButtonCharacter.h"
#include "gfx/GFxAction.h"
#include "dao_vc8_intrin.h"
#include <new>

// FUNCTION: 0x00970820
bool GFxButtonCharacter::IsTabable() const
{
    if (!GetVisible())
        return false;
    if (!IsTabEnabledFlagDefined())
    {
        GASObject *pproto = pProto;
        if (pproto)
        {
            GASValue val;
            const GASEnvironment *penv = GetASEnvironment();
            if (pproto->GetMemberRaw(penv->GetSC(), penv->CreateConstString("tabEnabled"), &val))
                return val.ToBool(penv);
        }
        return true;
    }
    return IsTabEnabledFlagTrue();
}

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

struct ChainedHashValue
{
    Key key;
    unsigned data;
};

struct ChainedHashEntry
{
    int next;
    ChainedHashValue value;

    __forceinline ChainedHashEntry(const ChainedHashEntry &o)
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
    __forceinline void SetValue(const ChainedHashValue &v)
    {
        value = v;
    }
};

struct Table
{
    unsigned count, mask;
    ChainedHashEntry entries[1];
};

class ScaleformOwner
{
  public:
    Table *table;
    void FUN_00973660(unsigned);
    void FUN_00973C70(const ChainedHashValue &, unsigned);
};

// Inserts a hashed entry, moving the displaced entry and fixing its chain when
// the home slot is occupied.

// From src/ThirdParty_Scaleform/0x00973C70_FUN_00973C70.cpp
// FUNCTION: 0x00973C70
void ScaleformOwner::FUN_00973C70(const ChainedHashValue &value, unsigned hash)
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
    ChainedHashEntry *e = &t->entries[index];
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

    ChainedHashEntry *freeEntry = &t->entries[freeIndex];
    if ((e->Hash() & t->mask) == index)
    {
        new (freeEntry) ChainedHashEntry(*e);
        e->SetValue(value);
        e->next = freeIndex;
    }
    else
    {
        ChainedHashEntry *prev = &t->entries[e->Hash() & t->mask];
        while (prev->next != index)
        {
            prev = &t->entries[prev->next];
        }
        new (freeEntry) ChainedHashEntry(*e);
        prev->next = freeIndex;
        e->SetValue(value);
        e->next = -1;
    }
}
