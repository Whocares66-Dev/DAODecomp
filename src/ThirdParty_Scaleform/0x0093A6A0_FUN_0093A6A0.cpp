// best attempt, score 0 (0 = match), GPT-6.1 Terra (Codex): Byte-identical best
// uses invented Table member and incorrectly declares free FUN_00930D10 as a
// member; corrected free declarations add two bytes at +0x43 from the unused
// fastcall EDX argument. Explored register allocation and evaluation ordering;
// a truthful source declaration for FUN_00980310 remains unresolved.
struct RefObj
{
    char pad[12];
    int refs;
    void FUN_009802B0();
};
struct Value
{
    unsigned char type;
    RefObj *obj;
    int extra[2];
    void FUN_00983360();
};
struct Arg
{
    char pad[0x108];
    int a, b;
};
struct Context
{
    char pad[0x78];
    Arg *arg;
    void *FUN_00930D10();
};
struct Table
{
    RefObj *FUN_00980310(const char *, int, unsigned);
};
struct State
{
    char pad[0x23c];
    Table table;
    char pad2[0x57];
    unsigned char flag;
};
struct Checker
{
    bool FUN_00982F20(Context *);
};
struct Target
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual void f5c();
    virtual void f60();
    virtual void f64();
    virtual void f68();
    virtual void f6c();
    virtual void f70();
    virtual void f74();
    virtual void f78();
    virtual void f7c();
    virtual void f80();
    virtual void f84();
    virtual void f88();
    virtual void f8c(bool);
};

struct GASObject
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual bool vfunction5(Context *, int *, Checker *, Value *);
    virtual void f18();
    virtual void f1c();
    virtual void f20(Arg **, RefObj **);
    char pad[0x1c];
    State *state;
    bool FUN_00920270(Arg **, const char *, Value *);
};
struct GASGlobalObject : GASObject
{
    bool vfunction5(Context *, int *, Checker *, Value *);
};
// Updates the version property and forwards the lookup to GASObject.
// FUNCTION: 0x0093A6A0
bool GASGlobalObject::vfunction5(Context *ctx, int *key, Checker *check, Value *value)
{
    Value v;
    Arg **arg = &ctx->arg;
    if (*key == ctx->arg->a)
    {
        state->flag = !check->FUN_00982F20(ctx) + 1;
        if (state->flag == 1)
        {
            RefObj *p = state->table.FUN_00980310("2.2.61", 6, 0);
            ++p->refs;
            v.type = 5;
            v.obj = p;
            ++p->refs;
            FUN_00920270(arg, "gfxVersion", &v);
            if (v.type >= 5)
                v.FUN_00983360();
            if (!--p->refs)
                p->FUN_009802B0();
        }
        else
        {
            check = (Checker *)state->table.FUN_00980310("gfxVersion", 10, 0);
            RefObj *&p = *(RefObj **)&check;
            ++p->refs;
            f20(arg, &p);
            RefObj *q = p;
            --q->refs;
            if (!q->refs)
                q->FUN_009802B0();
        }
        v.type = 10;
        bool result = GASObject::vfunction5(ctx, key, (Checker *)&v, value);
        if (v.type >= 5)
            v.FUN_00983360();
        return result;
    }
    if (state->flag == 1 && *key == ctx->arg->b)
    {
        Target *target = (Target *)ctx->FUN_00930D10();
        if (target)
        {
            Context *c = ctx;
            target->f8c(check->FUN_00982F20(c));
        }
    }
    return GASObject::vfunction5(ctx, key, check, value);
}
