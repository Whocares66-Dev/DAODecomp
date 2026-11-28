struct RC
{
    int pad[3];
    int refs;
    void Free();
};
struct Holder
{
    int pad[3];
    RC *rc;
};
struct Src
{
    Holder *Get();
};

struct Base1
{
    virtual void v0();
    char pad[0x30];
};
struct Base2
{
    virtual void v0();
    virtual void Handle(int a1, int a2, int a3, Src *a4);
};
struct D : Base1, Base2
{
    void Callee(int a, int b, int c, RC **p, int d, int e);
    virtual void Handle(int a1, int a2, int a3, Src *a4);
};

// FUNCTION: 0x009C0730
void D::Handle(int a1, int a2, int a3, Src *a4)
{
    if (a4)
    {
        RC *p = a4->Get()->rc;
        p->refs++;
        RC *q = p;
        Callee(a1, a2, 0x5e, &q, a3, 0);
        if (--p->refs == 0)
            p->Free();
    }
    else
    {
        Callee(a1, a2, 0x5e, 0, a3, 0);
    }
}
