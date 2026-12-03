#include "Fesl/ListenerSlot.h"
#include "Fesl/UserManagerListener.h"
void FUN_00432010();

#include <string.h>
struct FeslValue
{
    int vtable, pad4;
    __int64 lowKey, highKey;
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
    if (!value->highKey)
        *(FeslBufferOwner **)(self + 0x30) = entry;
    if (inserted)
    {
        name = (const char *)entry;
        ((void(__thiscall *)(int *, Callback, int, int, int))FUN_004380E0)(
            (int *)(self + 0xc0), (Callback)Fesl::ListenerSlot(&Fesl::UserManagerListener::vf04), (int)value,
            (int)&name, 1);
    }
    return entry;
}
