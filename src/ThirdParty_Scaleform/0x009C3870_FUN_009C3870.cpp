namespace GMemory
{
void __stdcall Free(void *);
}
struct FUN_0097B320_t
{
    int refs;
    void ReleasePair();
};
struct RefThing
{
    int *FUN_00419080();
};
struct Input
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
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual RefThing *f16();
    FUN_0097B320_t *FUN_0097DC20();
};
struct FUN_009C3870_t
{
    char pad[0x30];
    int *unk30;
    RefThing *unk34;
    FUN_0097B320_t *unk38;
    void FUN_009C3870(Input *);
};
// Updates and releases the associated reference-counted objects.
// FUNCTION: 0x009C3870
void FUN_009C3870_t::FUN_009C3870(Input *p)
{
    if (p)
    {
        FUN_0097B320_t *n = p->FUN_0097DC20();
        if (n)
            ++n->refs;
        FUN_0097B320_t *old = unk38;
        if (old && --old->refs <= 0)
        {
            old->ReleasePair();
            GMemory::Free(old);
        }
        unk38 = n;
        unk34 = p->f16();
        if (unk34)
        {
            int *q = unk34->FUN_00419080();
            int *old30 = unk30;
            if (old30 && --*old30 == 0)
                GMemory::Free(old30);
            unk30 = q;
        }
        else
        {
            int *old30 = unk30;
            if (old30 && --*old30 == 0)
                GMemory::Free(old30);
            unk30 = 0;
        }
    }
    else
    {
        unk34 = 0;
        int *old30 = unk30;
        if (old30 && --*old30 == 0)
            GMemory::Free(old30);
        unk30 = 0;
        FUN_0097B320_t *old = unk38;
        if (old && --old->refs <= 0)
        {
            old->ReleasePair();
            GMemory::Free(old);
        }
        unk38 = 0;
    }
}
