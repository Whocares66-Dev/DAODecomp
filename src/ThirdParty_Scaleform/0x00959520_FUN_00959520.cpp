namespace GMemory
{
void __stdcall Free(void *);
}
void __fastcall FUN_00957FD0(void *);
struct State
{
    int x[4];
};
void __fastcall FUN_00980BF0(State *);
struct FUN_0097B320_t
{
    int refs;
    void ReleasePair();
};
struct Node;
struct Array
{
    void *data;
    void FUN_00924320(int);
};
struct CallbackVTable
{
    void *unk0;
    void(__fastcall *release)(void *, int);
};
struct Callback
{
    int unk0, unk4;
    CallbackVTable *vtable;
};
struct Node
{
    Node *next;
    int unk4;
    FUN_0097B320_t *pair;
    Callback *callback;
    char pad10[0x10];
    State state;
    Array array;
};
struct Owner
{
    char pad0[0x58];
    Node *nodes;
};
// Cleans up the linked nodes and their associated resources.
// FUNCTION: 0x00959520
void __fastcall FUN_00959520(Owner *owner)
{
    FUN_00957FD0(owner);
    Node *node = owner->nodes;
    while (node)
    {
        Node *next = node->next;
        node->array.FUN_00924320(0);
        if (node->array.data)
            GMemory::Free(node->array.data);
        FUN_00980BF0(&node->state);
        Callback *callback = node->callback;
        if (callback)
            callback->vtable->release(callback, 0);
        FUN_0097B320_t *pair = node->pair;
        if (pair && --pair->refs <= 0)
        {
            pair->ReleasePair();
            GMemory::Free(pair);
        }
        GMemory::Free(node);
        node = next;
    }
}
