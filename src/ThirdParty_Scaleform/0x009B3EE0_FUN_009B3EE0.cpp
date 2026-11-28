namespace GMemory
{
void __stdcall Free(void *ptr);
}

struct Item;
struct ItemOps
{
    void(__thiscall *f0)(Item *);
    void(__fastcall *f1)(Item *, int);
};
struct Item
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Dispatch(int a, int b, int c);
    int unk4;
    ItemOps *ops;
};
struct Ref
{
    int refs;
    char flag;
};
struct Entry
{
    Ref *ref;
    Item *obj;
};

struct Holder
{
    char pad[0x67c];
    Entry *entries;
    unsigned count;
    void Run(short a, int b, int c);
};

// Iterates entries, drops dead references, and dispatches a virtual call on
// each.
// FUNCTION: 0x009B3EE0
void Holder::Run(short a, int b, int c)
{
    unsigned n = count;
    for (unsigned i = 0; i < n; i++)
    {
        Entry *e = &entries[i];
        if (e->obj && e->ref->flag == 0)
        {
            Ref *r = e->ref;
            if (r && --r->refs == 0)
                GMemory::Free(r);
            e->ref = 0;
            e->obj = 0;
        }
        Item *o = e->obj;
        if (o)
        {
            o->ops->f0(o);
            o->ops->f0(o);
            o->ops->f1(o, 0);
            o->Dispatch(a, b, c);
            o->ops->f1(o, 0);
        }
    }
}
