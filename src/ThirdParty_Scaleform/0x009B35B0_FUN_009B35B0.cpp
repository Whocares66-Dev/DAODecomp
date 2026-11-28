namespace GMemory
{
void __stdcall Free(void *);
}
struct Ref
{
    int count;
    char flag;
};
struct Item;
struct Ops
{
    void(__thiscall *acquire)(Item *);
    void(__fastcall *release)(Item *, int);
};
struct Object;
struct ObjectOps
{
    void *pad[20];
    bool(__thiscall *check)(Object *, void *, void *, int);
};
struct Object
{
    ObjectOps *ops;
};
struct Item
{
    int pad[2];
    Ops *ops;
    int unkC;
    Object object;
};
struct Entry
{
    Ref *ref;
    Item *item;
};
struct Array
{
    Entry *entries;
    unsigned size;
};
class GASNumberObject;
class GASEnvironment;
template <class T, class E> class GASPrototype
{
  public:
    char pad[0x58];
    Array *entries;
    bool FUN_009B35B0(void *, GASPrototype *);
};
// Searches the prototype entries for a matching object.
// FUNCTION: 0x009B35B0
template <> bool GASPrototype<GASNumberObject, GASEnvironment>::FUN_009B35B0(void *a, GASPrototype *b)
{
    if (this == b)
        return true;
    if (entries)
    {
        unsigned count = entries->size;
        for (unsigned i = 0; i < count; ++i)
        {
            Entry *e = &entries->entries[i];
            if (e->item && !e->ref->flag)
            {
                Ref *ref = e->ref;
                if (ref && --ref->count == 0)
                    GMemory::Free(ref);
                e->ref = 0;
                e->item = 0;
            }
            Item *p = e->item;
            if (p)
            {
                p->ops->acquire(p);
                p->ops->acquire(p);
                p->ops->release(p, 0);
                if (p->object.ops->check(&p->object, a, b, 1))
                {
                    p->ops->release(p, 0);
                    return true;
                }
                p->ops->release(p, 0);
            }
        }
    }
    return false;
}
