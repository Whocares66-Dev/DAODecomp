#include <string.h>
struct FeslValue
{
    int unk0, unk4;
    __int64 unk8, unk10;
};
struct Node;
struct Result
{
    Node *node;
    bool inserted;
};
struct FeslTree
{
    int unk0;
    Node *head;
    Node **FUN_00442250(Node **, FeslValue *);
    Result *FUN_00442400(Result *, FeslValue *, int);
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
struct Node
{
    virtual void f0();
    virtual FeslBufferOwner *f1();
    Node *next;
};
struct List
{
    int pad[5];
    Node *head;
    int FUN_00442C20(int, int);
};
typedef void(__thiscall *Callback)(void *, int, int, int);
void __fastcall FUN_004380E0(int *, void *, Callback, int, int, int);
void FUN_00442700();
// Finds or creates an entry and adds a value to its tree, notifying on
// insertion.
// FUNCTION: 0x00443630
FeslBufferOwner *__fastcall FUN_00443630(char *self, void *, FeslValue *value, __int64 id, const char *name)
{
    if (!value || id < 0)
        return 0;

    bool inserted = false;
    Node *head = *(Node **)(self + 0x18);
    FeslBufferOwner *entry;
    if (head)
    {
        Node *node = head;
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
    entry->tree.FUN_00442250((Node **)&name, value);
    if ((Node *)name == (Node *)&entry->tree.head)
    {
        *(bool *)&name = false;
        Result result;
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
