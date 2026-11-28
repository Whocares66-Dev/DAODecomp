struct Log;
struct RefObj
{
    int pad[3];
    int refs;
    void FUN_009802B0();
    __forceinline void Release()
    {
        --refs;
        if (refs == 0)
            FUN_009802B0();
    }
};
struct RefCountedStringManager
{
    int *FUN_0091FA10(int *, const char *);
};
struct Value
{
    unsigned char tag;
    char p1, p2, p3;
    int p4, p8, p12;
    int FUN_00983120(Log *);
    void FUN_00983360();
    double FUN_00983A20(Log *);
};
struct Widget;
struct Dispatch
{
    void(__fastcall *acquire)(void *);
    void(__fastcall *release)(void *, int);
};
struct Interface
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual bool get(Log *, int *, Value *);
};
// Keep the member slot reference alive while constructing the string argument.
typedef bool(__thiscall *GetMemberProc)(Interface *, Log *, int *, Value *);
__forceinline GetMemberProc &GetMemberSlot(Interface *p)
{
    return (*(GetMemberProc **)p)[6];
}
struct Object
{
    char pad[8];
    Dispatch *dispatch;
    int padC;
    Interface iface;
};
struct Service
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual Widget *get(int);
};
struct Context
{
    char pad[0x10];
    Service service;
};
typedef Widget *(__thiscall *GetStateProc)(Service *, int);
__forceinline Widget *GetWidget(Context *c)
{
    Service *service = &c->service;
    return (*(GetStateProc **)service)[3](service, 0x1a);
}
struct Root
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual Context *get();
};
struct Log
{
    char pad[0x74];
    Root *root;
};
struct State
{
    char pad[0x18];
    Log *log;
    int count;
    Value *FUN_00983430(unsigned);
};
struct Blob44
{
    unsigned v0, v1, v2, v3, v4, v5, v7, v8, v6, v9;
    unsigned short flags;
    unsigned short pad;
};
struct Widget
{
    char pad[8];
    Dispatch *dispatch;
    bool FUN_009AE7E0(const Blob44 &);
};
char *__fastcall FUN_00983430(State *, void *, unsigned);
bool FUN_0091FDE0(double);
// Applies supplied color and font settings to a widget.
// From src/ThirdParty_Scaleform/0x009325D0_FUN_009325D0.cpp
// FUNCTION: 0x009325D0
void FUN_009325D0(State *state)
{
    if (state->count < 1)
        return;
    Widget *widget = GetWidget(state->log->root->get());
    if (!widget)
        return;
    Object *object = (Object *)state->FUN_00983430(0)->FUN_00983120(state->log);
    if (object)
    {
        object->dispatch->acquire(object);
        Blob44 blob;
        __declspec(align(64)) int aligned;
        aligned = 0;
        Value value;
        blob.flags = 0;
        value.tag = 0;
        {
            int *ref;
            bool found = GetMemberSlot(&object->iface)(
                &object->iface, state->log,
                ((RefCountedStringManager *)state->log)->FUN_0091FA10((int *)&ref, "textColor"), &value);
            ((RefObj *)ref)->Release();
            if (found)
            {
                double n = value.FUN_00983A20(state->log);
                if (!FUN_0091FDE0(n))
                {
                    blob.flags |= 1;
                    blob.v0 = (unsigned)n;
                }
            }
        }
        // Reuse the string storage for its numeric conversion after releasing the
        // string.
        {
            union {
                int *ref;
                double n;
            } temp;
            bool found = GetMemberSlot(&object->iface)(
                &object->iface, state->log,
                ((RefCountedStringManager *)state->log)->FUN_0091FA10((int *)&temp.ref, "backgroundColor"), &value);
            ((RefObj *)temp.ref)->Release();
            if (found)
            {
                temp.n = value.FUN_00983A20(state->log);
                if (!FUN_0091FDE0(temp.n))
                {
                    blob.flags |= 2;
                    blob.v1 = (unsigned)temp.n;
                }
            }
        }
        {
            union {
                int *ref;
                double n;
            } temp;
            bool found = GetMemberSlot(&object->iface)(
                &object->iface, state->log,
                ((RefCountedStringManager *)state->log)->FUN_0091FA10((int *)&temp.ref, "indexBackgroundColor"),
                &value);
            ((RefObj *)temp.ref)->Release();
            if (found)
            {
                temp.n = value.FUN_00983A20(state->log);
                if (!FUN_0091FDE0(temp.n))
                {
                    blob.flags |= 4;
                    blob.v2 = (unsigned)temp.n;
                }
            }
        }
        {
            union {
                int *ref;
                double n;
            } temp;
            bool found = GetMemberSlot(&object->iface)(
                &object->iface, state->log,
                ((RefCountedStringManager *)state->log)->FUN_0091FA10((int *)&temp.ref, "selectedTextColor"), &value);
            ((RefObj *)temp.ref)->Release();
            if (found)
            {
                temp.n = value.FUN_00983A20(state->log);
                if (!FUN_0091FDE0(temp.n))
                {
                    blob.flags |= 8;
                    blob.v3 = (unsigned)temp.n;
                }
            }
        }
        {
            union {
                int *ref;
                double n;
            } temp;
            bool found = GetMemberSlot(&object->iface)(
                &object->iface, state->log,
                ((RefCountedStringManager *)state->log)->FUN_0091FA10((int *)&temp.ref, "selectedTextBackgroundColor"),
                &value);
            ((RefObj *)temp.ref)->Release();
            if (found)
            {
                temp.n = value.FUN_00983A20(state->log);
                if (!FUN_0091FDE0(temp.n))
                {
                    blob.flags |= 16;
                    blob.v4 = (unsigned)temp.n;
                }
            }
        }
        {
            union {
                int *ref;
                double n;
            } temp;
            bool found = GetMemberSlot(&object->iface)(
                &object->iface, state->log,
                ((RefCountedStringManager *)state->log)->FUN_0091FA10((int *)&temp.ref, "selectedIndexBackgroundColor"),
                &value);
            ((RefObj *)temp.ref)->Release();
            if (found)
            {
                temp.n = value.FUN_00983A20(state->log);
                if (!FUN_0091FDE0(temp.n))
                {
                    blob.flags |= 32;
                    blob.v5 = (unsigned)temp.n;
                }
            }
        }
        {
            union {
                int *ref;
                double n;
            } temp;
            bool found = GetMemberSlot(&object->iface)(
                &object->iface, state->log,
                ((RefCountedStringManager *)state->log)->FUN_0091FA10((int *)&temp.ref, "fontSize"), &value);
            ((RefObj *)temp.ref)->Release();
            if (found)
            {
                temp.n = value.FUN_00983A20(state->log);
                if (!FUN_0091FDE0(temp.n))
                {
                    blob.flags |= 64;
                    blob.v6 = (unsigned)temp.n;
                }
            }
        }
        {
            union {
                int *ref;
                double n;
            } temp;
            bool found = GetMemberSlot(&object->iface)(
                &object->iface, state->log,
                ((RefCountedStringManager *)state->log)->FUN_0091FA10((int *)&temp.ref, "readingWindowTextColor"),
                &value);
            ((RefObj *)temp.ref)->Release();
            if (found)
            {
                temp.n = value.FUN_00983A20(state->log);
                if (!FUN_0091FDE0(temp.n))
                {
                    blob.flags |= 128;
                    blob.v7 = (unsigned)temp.n;
                }
            }
        }
        {
            union {
                int *ref;
                double n;
            } temp;
            bool found = GetMemberSlot(&object->iface)(
                &object->iface, state->log,
                ((RefCountedStringManager *)state->log)->FUN_0091FA10((int *)&temp.ref, "readingWindowBackgroundColor"),
                &value);
            ((RefObj *)temp.ref)->Release();
            if (found)
            {
                temp.n = value.FUN_00983A20(state->log);
                if (!FUN_0091FDE0(temp.n))
                {
                    blob.flags |= 256;
                    blob.v8 = (unsigned)temp.n;
                }
            }
        }
        {
            union {
                int *ref;
                double n;
            } temp;
            bool found = GetMemberSlot(&object->iface)(
                &object->iface, state->log,
                ((RefCountedStringManager *)state->log)->FUN_0091FA10((int *)&temp.ref, "readingWindowFontSize"),
                &value);
            ((RefObj *)temp.ref)->Release();
            if (found)
            {
                temp.n = value.FUN_00983A20(state->log);
                if (!FUN_0091FDE0(temp.n))
                {
                    blob.flags |= 512;
                    blob.v9 = (unsigned)temp.n;
                }
            }
        }
        widget->FUN_009AE7E0(blob);
        if (value.tag >= 5)
            value.FUN_00983360();
        object->dispatch->release(object, 0);
    }
    widget->dispatch->release(widget, 0);
}

#include "gfx/GMemory.h"
#include "dao_vc8_intrin.h"

#pragma intrinsic(_ReadWriteBarrier, _ReadBarrier)
#include <math.h>
struct Entry
{
    int unk0;
    unsigned key;
    int unk8;
};
struct Table
{
    unsigned count, mask;
    Entry entries[1];
};
struct Holder
{
    Table *table;
    void FUN_00935940(unsigned);
    void FUN_009367C0(unsigned *, unsigned);
};
void __fastcall FUN_0099E960(Holder *);
// Resizes the table and reinserts occupied entries.
// From src/ThirdParty_Scaleform/0x00935940_FUN_00935940.cpp
// FUNCTION: 0x00935940
void Holder::FUN_00935940(unsigned n)
{
    unsigned offset = 0;
    if (n <= offset)
    {
        FUN_0099E960(this);
        return;
    }
    unsigned size;
    if (n < 8)
        size = 8;
    else
    {
        float input = (float)(n - 1);
        float v = (float)log(input);
        v = (float)(v / 0.6931471824645996);
        v = (float)(v + 1.0);
        size = 1 << (unsigned)v;
    }
    Holder result;
    result.table = 0;
    result.table = (Table *)GMemory::Alloc(size * 12 + 8);
    result.table->count = 0;
    result.table->mask = size - 1;
    for (unsigned i = 0; i < size; ++i)
        result.table->entries[i].unk0 = -2;
    if (table)
    {
        unsigned mask = table->mask;
        _ReadWriteBarrier();
        unsigned count = mask + 1;

        do
        {
            Entry *entry = &table->entries[offset];
            if (entry->unk0 != -2)
            {
                unsigned char *p = (unsigned char *)&entry->key;
                unsigned j = 4;
                unsigned hash = 0x1505;
                do
                {
                    unsigned c = p[--j];
                    hash = hash * 0x1003f + c;
                } while (j > 0);
                result.FUN_009367C0(&entry->key, hash);
                entry->unk0 = -2;
            }
            ++offset;
        } while (--count);
        GMemory::Free(table);
    }
    table = result.table;
}

#include "gfx/GMemory.h"

struct Ref
{
    int count;
    char unk4;
};
struct Node;
struct Ops
{
    void(__fastcall *first)(Node *);
    void(__fastcall *second)(Node *, int);
};
struct Node
{
    int unk0, unk4;
    Ops *unk8;
};
struct Data
{
    Ref *unk0;
    Node *unk4;
    Ref *unk8;
    Node *unkC;
    char pad10[0x1c];
    unsigned char unk2C;
};
// Compares two retained nodes and their validity flags.
// From src/ThirdParty_Scaleform/0x0094F280_FUN_0094F280.cpp
// FUNCTION: 0x0094F280
bool __fastcall FUN_0094F280(Data *p)
{
    if (p->unk4 && !p->unk0->unk4)
    {
        Ref *r = p->unk0;
        if (r && --r->count == 0)
            GMemory::Free(r);
        p->unk0 = 0;
        p->unk4 = 0;
    }
    Node *a = p->unk4;
    if (a)
    {
        a->unk8->first(a);
        a->unk8->first(a);
        a->unk8->second(a, 0);
    }
    if (p->unkC && !p->unk8->unk4)
    {
        Ref *r = p->unk8;
        if (r && --r->count == 0)
            GMemory::Free(r);
        p->unk8 = 0;
        p->unkC = 0;
    }
    Node *b = p->unkC;
    if (b)
    {
        b->unk8->first(b);
        b->unk8->first(b);
        b->unk8->second(b, 0);
    }
    bool result = !(a == b && (a || (p->unk2C & 1)) && (b || (p->unk2C & 2)));
    if (b)
        b->unk8->second(b, 0);
    if (a)
        a->unk8->second(a, 0);
    return result;
}
