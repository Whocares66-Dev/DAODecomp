struct Value
{
    unsigned char type;
    unsigned char pad1, pad2, pad3;
    int rest1, rest2, rest3;
    void *FUN_00983120(void *);
    void FUN_00983360();
};
struct Object
{
    void FUN_009BDA30(void *);
};
struct Interface
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual char f13(void *, void *, Value *);
};
struct Context
{
    char pad[0x10];
    Interface iface;
};
struct Data
{
    char pad[0x58];
    char field[0x238];
    Context *context;
};
struct Container
{
    char pad[0x78];
    Data *data;
};
struct Argument
{
    char pad[0x18];
    Container *container;
};
// Resolves a value and applies the associated object to its container.
// FUNCTION: 0x009BDBA0
void FUN_009BDBA0(Argument *arg)
{
    Value value;
    value.type = 0;
    Data **p = &arg->container->data;
    Data *data = *p;
    if (data->context->iface.f13(p, data->field, &value) && value.type != 11)
    {
        Object *obj = (Object *)value.FUN_00983120(arg->container);
        if (obj)
        {
            char *p = (char *)obj + 16;
            if (p)
                ((Object *)(p - 16))->FUN_009BDA30(arg->container);
        }
    }
    if (value.type >= 5)
        value.FUN_00983360();
}
