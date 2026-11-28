namespace GMemory
{
void __stdcall Free(void *);
}
struct GASObject;
struct EntryKey
{
    int refs;
    char alive;
};
struct Node;
struct NodeMethods
{
    void(__thiscall *acquire)(Node *);
    void(__fastcall *release)(Node *, int);
};
struct GASObject
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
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
    virtual bool v20(void *, GASObject *, bool);
};
struct Node
{
    int unk0, unk4;
    NodeMethods *methods;
    int unkC;
    GASObject object;
};
struct Entry
{
    EntryKey *key;
    Node *value;
};
struct Table
{
    Entry *entries;
    unsigned count;
};
struct GASButtonObject;
struct GASEnvironment;
template <class T, class E> struct GASPrototype
{
    char pad[0x50];
    Table *table;
    bool FUN_009BA8F0(void *, GASObject *);
};
// Searches prototype entries recursively for the specified object.
// From src/ThirdParty_Scaleform/0x009BA8F0_FUN_009BA8F0.cpp
// FUNCTION: 0x009BA8F0
template <> bool GASPrototype<GASButtonObject, GASEnvironment>::FUN_009BA8F0(void *arg, GASObject *other)
{
    if ((void *)this == (void *)other)
        return true;
    if (table)
    {
        unsigned count = table->count;
        for (unsigned i = 0; i < count; ++i)
        {
            Entry *e = &table->entries[i];
            if (e->value && !e->key->alive)
            {
                EntryKey *key = e->key;
                if (key && --key->refs == 0)
                    GMemory::Free(key);
                e->key = 0;
                e->value = 0;
            }
            Node *n = e->value;
            if (n)
            {
                n->methods->acquire(n);
                n->methods->acquire(n);
                n->methods->release(n, 0);
                bool result = n->object.v20(arg, other, true);
                if (result)
                {
                    n->methods->release(n, 0);
                    return true;
                }
                n->methods->release(n, 0);
            }
        }
    }
    return false;
}

#include <new>
namespace GMemory
{
void *__stdcall Alloc(unsigned);
}
struct Arg
{
    int unk0;
};
struct Object
{
    bool FUN_00920270(Arg *, const char *, int);
};
struct Dispatch
{
    void(__thiscall *addref)(Object *);
    void(__fastcall *release)(Object *, int);
};
struct Interface;
struct InterfaceVtable
{
    void *pad[2];
    int(__thiscall *type)(Interface *);
    void *pad2[15];
    bool(__thiscall *test)(Interface *);
};
struct Interface
{
    InterfaceVtable *vtable;
};
struct GASValue
{
    void FUN_00984200(Object *);
};
struct Input
{
    char pad[0x78];
    Arg arg;
};
struct State
{
    int unk0;
    GASValue *unk4;
    Interface *unk8;
    int pad[3];
    Input *input;
    int count;
    char *FUN_00983430(unsigned);
};

class GASMatrixObject
{
  public:
    int unk0, unk4;
    Dispatch *unk8;
    int unkC;
    Object object;
    GASMatrixObject(Input *) throw();
};
__forceinline GASMatrixObject *retain(Interface *iface)
{
    GASMatrixObject *p = iface ? (GASMatrixObject *)((char *)iface - 16) : 0;
    if (p)
        p->unk8->addref((Object *)p);
    return p;
}
// Creates or reuses a matrix object and assigns supplied components.
// From src/ThirdParty_Scaleform/0x009C61F0_FUN_009C61F0.cpp
// FUNCTION: 0x009C61F0
void FUN_009C61F0(State *state)
{
    GASMatrixObject *matrix;
    if (state->unk8 && state->unk8->vtable->type(state->unk8) == 15 && !state->unk8->vtable->test(state->unk8))
    {
        matrix = retain(state->unk8);
    }
    else
    {
        GASMatrixObject *allocated = (GASMatrixObject *)GMemory::Alloc(0x30);
        if (allocated)
        {
            allocated->unk4 = 0x56471e89;
            allocated->unk8 = (Dispatch *)0x9fe1234a;
            allocated = new (allocated) GASMatrixObject(state->input);
        }
        else
            allocated = 0;
        matrix = allocated;
    }
    state->unk4->FUN_00984200((Object *)matrix);
    if (state->count > 0)
    {
        Arg *arg = &state->input->arg;
        Object *obj = &matrix->object;
        obj->FUN_00920270(arg, "a", (int)state->FUN_00983430(0));
        if (state->count > 1)
        {
            obj->FUN_00920270(arg, "b", (int)state->FUN_00983430(1));
            if (state->count > 2)
            {
                obj->FUN_00920270(arg, "c", (int)state->FUN_00983430(2));
                if (state->count > 3)
                {
                    obj->FUN_00920270(arg, "d", (int)state->FUN_00983430(3));
                    if (state->count > 4)
                    {
                        obj->FUN_00920270(arg, "tx", (int)state->FUN_00983430(4));
                        if (state->count > 5)
                        {
                            obj->FUN_00920270(arg, "ty", (int)state->FUN_00983430(5));
                        }
                    }
                }
            }
        }
    }
    if (matrix)
        matrix->unk8->release((Object *)matrix, 0);
}
