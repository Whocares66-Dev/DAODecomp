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
