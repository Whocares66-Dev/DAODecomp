// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
struct FeslBlob
{
    void FUN_004311F0(int);
};
struct FeslNode
{
    void FUN_00433210(void (*callback)());
};
struct FeslParent
{
    char pad0[0x30];
    char pad30[0x40];
    FeslNode *child;
};
struct FeslObject
{
    int unk0;
    FeslParent *owner;
    int pad8[3];
    FeslBlob blob;
    int pad18[0x6c / 4];
    void FUN_00433420(unsigned int *);
};
void FUN_00432010();

// Tests a FESL value and initializes the embedded blob before forwarding it.
// From src/ThirdParty_Fesl/0x00433420_FUN_00433420.cpp
// FUNCTION: 0x00433420
void FeslObject::FUN_00433420(unsigned int *value)
{
    int size = value ? (int)((unsigned int)value & ((*value != 3) - 1)) : 0;
    blob.FUN_004311F0(size + 4);
    FeslNode *target = owner->child;
    if (target == 0)
        target = (FeslNode *)((char *)owner + 0x30);
    target->FUN_00433210(&FUN_00432010);
}

#include <string.h>
struct FeslValue
{
    int unk0, unk4;
    __int64 unk8, unk10;
};
struct FeslU14Node;
struct FeslU14Result
{
    FeslU14Node *node;
    bool inserted;
};
struct FeslTree
{
    int unk0;
    FeslU14Node *head;
    FeslU14Node **FUN_00442250(FeslU14Node **, FeslValue *);
    FeslU14Result *FUN_00442400(FeslU14Result *, FeslValue *, int);
};
struct FeslBufferOwner
{
    virtual void f0();
    virtual const char *f1();
    virtual __int64 f2();
    int pad[0x37];
    FeslTree tree;
    void Set(const char *, __int64);
};
struct FeslU14Node
{
    virtual void f0();
    virtual FeslBufferOwner *f1();
    FeslU14Node *next;
};
struct List
{
    int pad[5];
    FeslU14Node *head;
    int FUN_00442C20(int, int);
};
typedef void(__thiscall *Callback)(void *, int, int, int);
void __fastcall FUN_004380E0(int *, void *, Callback, int, int, int);
void FUN_00442700();
// Finds or creates an entry and adds a value to its tree, notifying on
// insertion.
// From src/ThirdParty_Fesl/0x00443630_FUN_00443630.cpp
// FUNCTION: 0x00443630
FeslBufferOwner *__fastcall FUN_00443630(char *self, void *, FeslValue *value, __int64 id, const char *name)
{
    if (!value || id < 0)
        return 0;

    bool inserted = false;
    FeslU14Node *head = *(FeslU14Node **)(self + 0x18);
    FeslBufferOwner *entry;
    if (head)
    {
        FeslU14Node *node = head;
        do
        {
            entry = 0;
            if (node)
            {
                entry = node->f1();
                node = node->next;
            }
            if (id > 0 && entry->f2() == id)
                goto found;
            if (strcmp(entry->f1(), name) == 0)
                goto found;
        } while (node);
    }
    entry = (FeslBufferOwner *)((List *)(self + 4))->FUN_00442C20(-1, 0);
found:
    entry->Set(name, id);
    entry->tree.FUN_00442250((FeslU14Node **)&name, value);
    if ((FeslU14Node *)name == (FeslU14Node *)&entry->tree.head)
    {
        *(bool *)&name = false;
        FeslU14Result result;
        entry->tree.FUN_00442400(&result, value, (int)name);
        inserted = true;
    }
    if (!value->unk10)
        *(FeslBufferOwner **)(self + 0x30) = entry;
    if (inserted)
    {
        name = (const char *)entry;
        ((void(__thiscall *)(int *, Callback, int, int, int))FUN_004380E0)((int *)(self + 0xc0), (Callback)FUN_00442700,
                                                                           (int)value, (int)&name, 1);
    }
    return entry;
}
