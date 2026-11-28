struct ScaleformStringRef
{
    struct Node *p;
};
struct Node
{
    int a, b, c;
};
struct ContextInner
{
    char pad[0x120];
    Node *node;
    char pad2[0x170];
    char flag;
};
struct Context
{
    char pad[0x78];
    ContextInner *inner;
    unsigned char type;
};
struct RefHolder;
bool FUN_0097BA20(ScaleformStringRef *, RefHolder *);
void __fastcall FUN_009808A0(Node *);
struct Value
{
    char type;
    bool FUN_00982F20(Context *);
    int FUN_00983120(void *);
};
struct GFxASCharacter;
struct Owner
{
    void FUN_00955B00(GFxASCharacter *);
    void FUN_00956140(GFxASCharacter *);
};
struct Delegate
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual bool f4(Context *, ScaleformStringRef *, Value *, int);
};
struct Container
{
    char pad[0x10];
    Delegate delegate;
};
struct GFxASCharacter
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
    virtual void f3c(ContextInner **, int);
    virtual Owner *f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual Context *f5c();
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
    virtual void f8c();
    virtual void f90();
    virtual void f94();
    virtual void f98();
    virtual void f9c();
    virtual void fa0();
    virtual void fa4();
    virtual void fa8();
    virtual void fac();
    virtual void fb0();
    virtual void fb4();
    virtual void fb8();
    virtual void fbc();
    virtual void fc0();
    virtual void fc4();
    virtual void fc8();
    virtual void fcc();
    virtual void fd0();
    virtual void fd4();
    virtual Container *fd8();
    virtual void fdc();
    virtual void fe0();
    virtual void fe4();
    virtual void fe8();
    virtual void fec();
    virtual bool ff0(int, Value *, int);
    char pad[0x66];
    unsigned char flags;
    int FUN_0097ED00(const ScaleformStringRef &);
    void FUN_0094D2A0(bool);
    bool FUN_0097EF20(Context *, ScaleformStringRef *, Value *, int);
};
// Processes a character property and forwards it to its delegate.
// FUNCTION: 0x0097EF20
bool GFxASCharacter::FUN_0097EF20(Context *ctx, ScaleformStringRef *key, Value *value, int arg)
{

    if (FUN_0097BA20(key, 0))
    {
        GFxASCharacter *self = (GFxASCharacter *)((char *)this - 0x6c);
        int id = self->FUN_0097ED00(*key);
        if (self->ff0(id, value, 0))
            return true;
        switch (id)
        {
        case 0x57:
            if (self->f5c()->inner->flag == 1)
            {
                if (value->FUN_00982F20(self->f5c()))
                    self->flags |= 2;
                else
                    self->flags &= ~2;
                if (((unsigned char *)this)[-2] & 2)
                    self->f40()->FUN_00955B00(self);
                else
                    self->f40()->FUN_00956140(self);
            }
            break;
        case 0x58:
            if (self->f5c()->inner->flag == 1)
                self->FUN_0094D2A0(value->FUN_00982F20(self->f5c()));
            break;
        }
    }
    if (ctx->type > 6)
    {
        if (key->p == ctx->inner->node && value->type != 10)
            f3c(&ctx->inner, value->FUN_00983120(0));
    }
    else
    {
        if (!key->p->c)
            FUN_009808A0(key->p);
        if (ctx->inner->node->c == key->p->c && value->type != 10)
            f3c(&ctx->inner, value->FUN_00983120(0));
    }
    Container *container = ((GFxASCharacter *)((char *)this - 0x6c))->fd8();
    if (container)
        return container->delegate.f4(ctx, key, value, arg);
    return false;
}
