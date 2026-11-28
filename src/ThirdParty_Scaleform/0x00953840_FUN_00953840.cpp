struct Ref
{
    int unk0[3];
    int count;
};
struct VTable
{
    void(__thiscall *addref)(void *);
};
struct Object
{
    int unk0[2];
    VTable *unk8;
};
struct Counter
{
    int count;
};
struct GASValue
{
    int unk0[3];
    void FUN_00980E00(const GASValue *, unsigned char);
};
struct Source
{
    Ref *ref;
    Object *object;
    Counter *counter;
    GASValue value;

    __forceinline Source(const Source &other)
    {
        const Source *src = &other;
        ref = src->ref;
        ++ref->count;
        Object *o = src->object;
        if (o)
            o->unk8->addref(o);
        object = src->object;
        Counter *c = src->counter;
        if (c)
            ++c->count;
        counter = src->counter;
        value.FUN_00980E00(&src->value, 0);
    }
};
struct Destination
{
    int nextIndex;
    Source data;
    Destination *FUN_00953840(Source *, int);
};
// Copies a hash entry and sets its chain index; the concrete class name is
// unknown.
// FUNCTION: 0x00953840
Destination *Destination::FUN_00953840(Source *src, int next)
{
    nextIndex = next;
    data.Source::Source(*src);
    return this;
}
