struct GASValue
{
    unsigned char type;
    int a, b, c;
    GASValue *FUN_00983020(GASValue *dst, unsigned int flags);
};
struct Env
{
    char pad[0x124];
    int unk124;
};
struct Ctx
{
    Env *env;
};

void __fastcall FUN_00980BF0(GASValue *state);
void __fastcall FUN_00983360(GASValue *v);

struct GASObject
{
    bool vfunction13(Ctx *ctx, int *a, GASValue *v, unsigned char *p);
};

struct Holder
{
    char pad0[0x10];
    GASObject obj;
    char pad1[0x38 - 0x10 - sizeof(GASObject)];
    struct Sub
    {
        int x;
        void FUN_00980E50(GASValue *v);
    } unk38;
    bool Run(Ctx *ctx, GASValue *p2);
};

// FUNCTION: 0x0096EE10
bool Holder::Run(Ctx *ctx, GASValue *p2)
{
    GASValue v;
    unk38.FUN_00980E50(p2->FUN_00983020(&v, 0));
    FUN_00980BF0(&v);
    *(unsigned char *)&p2 = 3;
    v.type = 10;
    obj.vfunction13(ctx, &ctx->env->unk124, &v, (unsigned char *)&p2);
    if (v.type >= 5)
        FUN_00983360(&v);
    return true;
}
