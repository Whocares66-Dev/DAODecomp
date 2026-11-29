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
