struct Val
{
    unsigned char type;
    int pad[3];
    double ToNumber(void *ctx);
    void Release();
};
struct Obj78
{
    char pad[0x1d8];
    int a;
    int b;
};
struct Ctx
{
    char pad[0x78];
    Obj78 *p78;
};
struct Sink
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
    virtual void Get(Obj78 **self, void *field, Val *out);
};
struct Holder
{
    char pad[0x10];
    Sink sink;
    void Run(Ctx *c, double *out);
};

// FUNCTION: 0x009C6B20
void Holder::Run(Ctx *c, double *out)
{
    Val v[2];
    Obj78 **pp = &c->p78;
    Sink *s = &sink;
    v[0].type = 0;
    v[1].type = 0;
    s->Get(pp, &(*pp)->pad[0x1d8], &v[0]);
    s->Get(pp, &(*pp)->pad[0x1dc], &v[1]);
    double x = v[0].ToNumber(c);
    double y = v[1].ToNumber(c);
    out[0] = x;
    out[1] = y;
    Val *p = v + 2;
    int i = 1;
    do
    {
        --p;
        if (p->type >= 5)
            p->Release();
        --i;
    } while (i >= 0);
}
