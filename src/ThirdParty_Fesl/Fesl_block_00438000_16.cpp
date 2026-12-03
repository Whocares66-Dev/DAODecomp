// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"
#include "Fesl/FeslDateTime.h"
struct FeslRequestState
{
    virtual void f0();
    virtual void f1();
    virtual int f2();
};
struct FeslGroupEntry
{
    char pad[0x40];
    char *begin;
    char *end;
};
struct Manager
{
    FeslGroupEntry *FUN_00439C00(void *);
};
struct Service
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
    virtual Manager *f15();
};
FeslRequestState *FUN_0041E260();
__forceinline bool ready()
{
    return FUN_0041E260() && (FUN_0041E260()->f2() == 5 || FUN_0041E260()->f2() == 4);
}

struct Payload
{
    void FUN_00438FB0();
    void FUN_0041CEC0(void *p, int unused);
};
struct FeslGroupNode
{
    FeslGroupNode *next;
    int unk4;
    Payload payload;
    int pad[29];
};
struct List : FeslGroupNode
{
    void FUN_0043A8C0();
};

#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
extern int DAT_00AE56F8;
struct Elem
{
    int data[8];
};
struct FeslStringVector
{
    Elem *first, *last, *end;
    int alloc;
    void FUN_00438ED0(Elem *, Elem *);
};
void __stdcall FUN_0041CEC0(void *, int);
struct FeslRecord
{
    char *first, *last, *end;
    int alloc;
    int vtable;
    FeslStringVector block;
    int pad[(0x78 - 0x24) / 4];
    Fesl::FeslDateTime date;
    char unk84;
};

// From src/ThirdParty_Fesl/0x0043A260_FUN_0043A260.cpp
// Counts entries associated with the object when the service is in an allowed
// state.
// FUNCTION: 0x0043A260
int __fastcall FUN_0043A260(char *self)
{
    if (!ready())
        return -1;
    Manager *manager = reinterpret_cast<Service *>(DAT_00C1D9E4)->f15();
    FeslGroupEntry *entry = manager->FUN_00439C00(self + 4);
    if (entry)
        return (entry->end - entry->begin) / 0x88;
    return 0;
}

// From src/ThirdParty_Fesl/0x0043A8C0_FUN_0043A8C0.cpp
// Walks the linked list, cleans up each payload, and frees each node.
// FUNCTION: 0x0043A8C0
void List::FUN_0043A8C0()
{
    FeslGroupNode *node = next;
    FeslGroupNode *current;
    while (node != this)
    {
        current = node;
        node = current->next;
        current->payload.FUN_00438FB0();
        payload.FUN_0041CEC0(current, 0x80);
    }
}

// From src/ThirdParty_Fesl/0x0043B2C0_FUN_0043B2C0.cpp
// Destroys a range of records and releases their buffers.
// FUNCTION: 0x0043B2C0
void __stdcall FUN_0043B2C0(FeslRecord *first, FeslRecord *last)
{
    if (first < last)
    {
        FeslStringVector *b = &first->block;
        do
        {
            ((Fesl::FeslDateTime *)((char *)b + 0x64))->Fesl::FeslDateTime::~FeslDateTime();
            _ReadWriteBarrier();

            *(int *)((char *)b - 4) = (int)&DAT_00AE56F8;
            _ReadWriteBarrier();
            b->FUN_00438ED0(b->first, b->last);
            if (b->first)
                ((void(__thiscall *)(int *, void *, int))FUN_0041CEC0)(&b->alloc, b->first, (b->end - b->first) * 32);
            if (*(char **)((char *)b - 12) - first->first > 1 && first->first)
                ((void(__thiscall *)(int *, void *, int))FUN_0041CEC0)((int *)((char *)b - 8), first->first,
                                                                       *(char **)((char *)b - 12) - first->first);
            ++first;
            b = (FeslStringVector *)((char *)b + sizeof(FeslRecord));
        } while (first < last);
    }
}
