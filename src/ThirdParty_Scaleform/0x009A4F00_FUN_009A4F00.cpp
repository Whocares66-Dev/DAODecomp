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
struct Ptr
{
    Obj *p;
};
struct RefObj
{
    int pad[3];
    int count;
    void FUN_009802B0();
};
struct Value
{
    unsigned char type;
    int pad[3];
    void FUN_00983360();
};
struct Context
{
    char pad[0x23c];
    unsigned *table;
};
struct Source
{
    char pad[0x78];
    Context *context;
};
struct Interface
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void set(Context **, RefObj **, Value *, Value *);
    virtual void vf34();
    virtual void vf38();
    virtual void init(Context **, Ptr *);
};
struct Owner
{
    char pad[0x10];
    Interface iface;
};
Ptr *__fastcall FUN_00939640(void *, void *, Ptr *, unsigned);
RefObj *__fastcall FUN_00980310(unsigned **, void *, const char *, int, unsigned);
// Initializes an interface and assigns its width and height properties.
// FUNCTION: 0x009A4F00
void __fastcall FUN_009A4F00(Owner *self, void *, Source *source)
{
    Context **context = &source->context;
    Context *c;
    ((Ptr * (__thiscall *)(void *, Ptr *, unsigned)) FUN_00939640)(*context, (Ptr *)&source, 30);
    Interface *iface = &self->iface;
    iface->init(context, (Ptr *)source);
    if (source)
        ((Obj *)source)->ops->release((Obj *)source, 0);
    Value &value = *(Value *)&source;
    Value result;
    c = *context;
    value.type = 4;
    result.type = 10;
    RefObj *key =
        ((RefObj * (__thiscall *)(unsigned **, const char *, int, unsigned)) FUN_00980310)(&c->table, "width", 5, 0);
    ++key->count;
    iface->set(context, &key, &result, &value);
    {
        RefObj *k = key;
        --k->count;
        if (!*(&k->count))
            k->FUN_009802B0();
    }
    if (result.type >= 5)
        result.FUN_00983360();
    c = *context;
    value.type = 4;
    result.type = 10;
    key = ((RefObj * (__thiscall *)(unsigned **, const char *, int, unsigned)) FUN_00980310)(&c->table, "height", 6, 0);
    ++key->count;
    iface->set(context, &key, &result, &value);
    {
        RefObj *k = key;
        --k->count;
        if (!*(&k->count))
            k->FUN_009802B0();
    }
    if (result.type >= 5)
        result.FUN_00983360();
}
