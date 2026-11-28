class GSemaphore
{
  public:
    bool ObtainSemaphore(int value, int timeout);
};
class GSemaphoreWaitableIncrement
{
  public:
    int unk0;
    GSemaphore *semaphore;
    int increment;
    bool vfunction3_for_GAcquireInterface();
};

// From src/ThirdParty_Scaleform/0x00417230_FUN_00417230.cpp
// FUNCTION: 0x00417230
bool GSemaphoreWaitableIncrement::vfunction3_for_GAcquireInterface()
{
    if (semaphore == 0)
        return false;
    return semaphore->ObtainSemaphore(increment, 0);
}

#include <intrin.h>

#pragma intrinsic(_ReadWriteBarrier)
struct Ref;
struct Ops
{
    void(__thiscall *add)(Ref *);
    void(__fastcall *release)(Ref *, int);
};
struct Ref
{
    int unk0, unk4;
    Ops *unk8;
};
struct Source
{
    int *unk0;
    Ref **unk4;
};
struct Data
{
    int unk0;
    Ref *unk4;
    void FUN_00922D40(Source *);
};
struct Value
{
    unsigned unk0;
    Data data;
    Value *FUN_009869A0(const Value *);
};
Value *__fastcall FUN_009869A0(Value *, void *, const Value *);
struct HashObject
{
    unsigned FUN_00961670(unsigned);
};
struct Table
{
    unsigned count, mask;
    Value entries[1];
};
struct TableRef
{
    Table *table;
    void FUN_00926410(unsigned);
    void FUN_00927B10(Source *, unsigned);
};
// Inserts a value into a hash table, relocating an existing entry when needed.
// From src/ThirdParty_Scaleform/0x00927B10_FUN_00927B10.cpp
// FUNCTION: 0x00927B10
void TableRef::FUN_00927B10(Source *src, unsigned hash)
{
    Value *entry;
    *(Value *volatile *)&entry = 0;
    if (!table)
        FUN_00926410(8);
    else if (table->count * 5 > table->mask * 4 + 4)
        FUN_00926410(table->mask * 2 + 2);
    Table *initial = table;
    hash &= initial->mask;
    _ReadWriteBarrier();
    unsigned index = hash;
    ++initial->count;
    Table *t = table;
    entry = &t->entries[index];
    if (entry->unk0 == 0xfffffffe)
    {
        Ref **p = src->unk4;
        int v = *src->unk0;
        if (*p)
            (*p)->unk8->add(*p);
        Ref *ref = *p;
        entry->unk0 = -1;
        entry->data.unk0 = v;
        if (ref)
            ref->unk8->add(ref);
        entry->data.unk4 = ref;
        if (ref)
            ref->unk8->release(ref, 0);
    }
    else
    {
        unsigned next = index;
        do
        {
            next = (next + 1) & t->mask;
        } while (t->entries[next].unk0 != 0xfffffffe);
        Value *dest = &t->entries[next];
        unsigned mask = t->mask;
        unsigned n = 4, h = 0x1505;
        do
        {
            h = h * 0x1003f + ((unsigned char *)&entry->data)[--n];
        } while (n > 0);
        if ((h & mask) == index)
        {
            if (dest)
                dest->FUN_009869A0(entry);
            entry->data.FUN_00922D40(src);
            entry->unk0 = next;
        }
        else
        {
            unsigned i = ((HashObject *)entry)->FUN_00961670(mask);
            Value *prev = &t->entries[i];
            while (prev->unk0 != index)
                prev = &t->entries[prev->unk0];
            if (dest)
                dest->FUN_009869A0(entry);
            prev->unk0 = next;
            entry->data.FUN_00922D40(src);
            entry->unk0 = -1;
        }
    }
}

template <class T> class __declspec(novtable) GFxLogBase;
#include "GASFnCall.h" // verified class header (tools/adopt.py)
struct FUN_00980F10Class
{
    bool FUN_00980F10(int);
};
struct Wrapper
{
    void FUN_00980CD0(const GASFnCall &, int);
    void FUN_00983360();
};
inline GASFnCall::~GASFnCall()
{
    unk0C.FUN_00980BF0();
}
struct Log
{
    virtual void unused();
    virtual bool enabled();
};
void FUN_009333D0(Log *, const char *);
// Invokes a value as a function, reporting an error when it is not callable.
// From src/ThirdParty_Scaleform/0x00934120_FUN_00934120.cpp
// FUNCTION: 0x00934120
bool FUN_00934120(GASValue *value, char *result, int a, Log *log, int b, int c, int d)
{
    State tmp;
    int storage[9];
    GASFnCall *call = (GASFnCall *)storage;
    value->FUN_00983020((GASValue *)&tmp, (unsigned)log);
    if (result)
    {
        ((Wrapper *)result)->FUN_00983360();
        *result = 0;
    }
    if (((FUN_00980F10Class *)&tmp)->FUN_00980F10(0))
    {
        ((Wrapper *)&tmp)->FUN_00980CD0(call->GASFnCall::GASFnCall((int)result, (GASValue *)a, (unsigned)log, b, c), d);
        call->GASFnCall::~GASFnCall();
        tmp.FUN_00980BF0();
        return true;
    }
    if (log && log->enabled())
        FUN_009333D0(log, "Error: Invoked method is not a function\n");
    tmp.FUN_00980BF0();
    return false;
}
