// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
struct FeslNode
{
    void FUN_00433210(void (*)());
};
struct FeslObject
{
    int pad0;
    FeslObject *owner;
    int pad8[26];
    FeslNode *child;
    void FUN_00433400();
};
void FUN_00432080();
// Forwards a callback to the nested object, using the embedded object when
// needed.
// From src/ThirdParty_Fesl/0x00433400_FUN_00433400.cpp
// FUNCTION: 0x00433400
void FeslObject::FUN_00433400()
{
    FeslObject *p = owner;
    FeslNode *target = p->child;
    if (!target)
        target = (FeslNode *)((char *)p + 0x30);
    target->FUN_00433210(&FUN_00432080);
}

typedef void (*Callback)();
void FUN_00437B80();
void FUN_004380E0();
typedef void(__thiscall *ForEachCallback)(int *, Callback, int, void *, int);
class FeslTree
{
  public:
    int FUN_00442E80(int);
};
struct FeslU13Node
{
    virtual void unused();
    virtual void *value();
    FeslU13Node *next;
};
struct List
{
    char pad[0x14];
    FeslU13Node *head;
};
__forceinline char *nextValue(FeslU13Node *&node)
{
    char *result = 0;
    if (node)
    {
        result = (char *)node->value();
        node = node->next;
    }
    return result;
}
void FUN_004425C0();
typedef void(__thiscall *RemoveObject)(void *, void *, int);
// Searches the list for an object and updates its tree and registration.
// From src/ThirdParty_Fesl/0x004432C0_FUN_004432C0.cpp
// FUNCTION: 0x004432C0
void __fastcall FUN_004432C0(char *self, void *, int arg, char *object)
{

    if (object && arg)
    {
        List *list = (List *)(self + 4);

        if (list->head)
        {
            FeslU13Node *node = list->head;
            do
            {
                char *found = nextValue(node);
                if (object == found)
                {
                    ((FeslTree *)(found + 0xe0))->FUN_00442E80(arg);
                    ((ForEachCallback)FUN_004380E0)((int *)(self + 0xc0), FUN_00437B80, arg, &object, 1);
                    if (*(int *)(found + 0xf4) == 0)
                        ((RemoveObject)FUN_004425C0)(list, found, 1);
                    return;
                }
            } while (node);
        }
    }
}
