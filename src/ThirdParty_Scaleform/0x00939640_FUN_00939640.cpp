struct Obj;
struct Ops
{
    void(__thiscall *add)(Obj *);
    void(__fastcall *release)(Obj *, int);
};
struct Obj
{
    int pad[2];
    Ops *ops;
};
struct Key
{
    void *p;
};
struct Ptr
{
    Obj *p;
    Ptr() : p(0)
    {
    }
    Ptr(const Ptr &x) throw()
    {
        if (x.p)
            x.p->ops->add(x.p);
        p = x.p;
    }
    ~Ptr() throw()
    {
        if (p)
            p->ops->release(p, 0);
    }
};
struct Entry
{
    int pad;
    Ptr object;
    int other;
};
struct Table
{
    Entry *entries;
    int FUN_00918FC0(const unsigned *);
    __forceinline Ptr *Find(const unsigned *key)
    {
        int i = FUN_00918FC0(key);
        if (i < 0)
            return 0;
        Entry *e = (Entry *)((char *)entries + (i * 3 + 3) * 4);
        return e ? &e->object : 0;
    }
};
Obj *__fastcall FUN_00939590(void *, void *, const Key &);
// Looks up an object, creating it when absent, and returns a retained
// reference.
// FUNCTION: 0x00939640
Ptr *__fastcall FUN_00939640(void *self, void *, Ptr *out, unsigned key)
{
    unsigned state = 0;
    volatile unsigned resultState = state;
    Table *t = (Table *)((char *)self + 0x270);
    Ptr *p = t->Find(&key);
    if (!p)
    {
        typedef Obj *(__thiscall * Create)(void *, const Key &);
        ((Create)FUN_00939590)(self, *(Key *)((char *)self + key * 4 + 0x10));
        p = t->Find(&key);
    }
    out->Ptr::Ptr(p ? *p : (state |= 1, key = 0, *(Ptr *)&key));
    if (state & 1)
        ((Ptr *)&key)->~Ptr();
    return out;
}
