struct Value
{
    unsigned char type;
    unsigned char unk1;
    short unk2;
    int unk4, unk8, unkC;
    void FUN_00983360();
};
struct RefThingCtor;
struct ScaleformObject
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
    virtual bool v13(void *, void *, Value *);
};
struct RefThingCtor
{
    ScaleformObject *FUN_00983240(void *);
};
struct Compare
{
    int FUN_009B73F0(Value *, Value *);
    char unk[28];
};
__forceinline int DoCompare(Compare *c, Value *a, Value *b)
{
    return c->FUN_009B73F0(a, b);
}
struct Context
{
    char pad0[4];
    void **unk4;
    char *unk8;
    int unkC;
    Compare *unk10;
    unsigned unk14;
    int FUN_009B7880(RefThingCtor *, RefThingCtor *);
};
// Compares two values across the configured fields.
// FUNCTION: 0x009B7880
int Context::FUN_009B7880(RefThingCtor *a, RefThingCtor *b)
{
    Value empty;
    empty.type = 0;
    if (!a)
        a = (RefThingCtor *)&empty;
    if (!b)
        b = (RefThingCtor *)&empty;
    void *context = unk8 + 0x78;
    for (unsigned i = 0; i < unk14; ++i)
    {
        ScaleformObject *x = a->FUN_00983240(unk8);
        ScaleformObject *y = b->FUN_00983240(unk8);
        if (x && y)
        {
            Value vx, vy;
            vx.type = 0;
            vy.type = 0;
            void *field = (char *)*unk4 + i * 4;
            if (x->v13(context, field, &vx) && y->v13(context, field, &vy))
            {
                int result = DoCompare(&unk10[i], &vx, &vy);
                if (result)
                {
                    if (vy.type >= 5)
                        vy.FUN_00983360();
                    if (vx.type >= 5)
                        vx.FUN_00983360();
                    if (empty.type >= 5)
                        empty.FUN_00983360();
                    return result;
                }
            }
            if (vy.type >= 5)
                vy.FUN_00983360();
            if (vx.type >= 5)
                vx.FUN_00983360();
        }
    }
    if (empty.type >= 5)
        empty.FUN_00983360();
    return 0;
}
