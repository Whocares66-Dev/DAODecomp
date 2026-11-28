namespace GMemory
{
void *__stdcall Alloc(unsigned int);
}
struct Value
{
    int a, b, c;
    void FUN_00980BA0(void *, unsigned char);
    void FUN_00980BF0();
    void FUN_00980E50(const Value &);
};
struct Data
{
    unsigned char type;
    unsigned char p1, p2, p3;
    int a, b, c;
    void FUN_00983480(const void *);
    void FUN_00983360();
};
struct Key;
struct Table
{
    int a;
    void FUN_0099DAC0(Key **, const Value &, bool);
};
struct Context
{
    int a;
    unsigned char b;
};
class GASStringContext;
class GASString;
class GASFunctionRef;
class GASValue;
struct GASObject
{
    int pad[5];
    Table *table;
    virtual bool Watch(GASStringContext *, const GASString &, const GASFunctionRef &, const GASValue &);
};
// Copies a value and associates it with a key in the object's table.
// FUNCTION: 0x0099DC90
bool GASObject::Watch(GASStringContext *psc, const GASString &name, const GASFunctionRef &callback,
                      const GASValue &user)
{
    Context *context = (Context *)psc;
    Key **key = (Key **)&name;
    const Value *value = (const Value *)&callback;
    const void *data = &user;
    Value local;
    Data d;
    local.FUN_00980BA0(0, 0);
    d.type = 0;
    local.FUN_00980E50(*value);
    d.FUN_00983480(data);
    if (!table)
    {
        Table *p = (Table *)GMemory::Alloc(4);
        if (p)
            p->a = 0;
        else
            p = 0;
        table = p;
    }
    table->FUN_0099DAC0(key, local, context->b > 6);
    if (d.type >= 5)
        d.FUN_00983360();
    local.FUN_00980BF0();
    return true;
}
