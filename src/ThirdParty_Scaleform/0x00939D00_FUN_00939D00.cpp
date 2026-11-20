struct Inner {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual int v6(int a);
};
struct Base0 { virtual void b0(); int a, b, c; };
struct Holder : Base0, Inner {
};
struct GASSuperObject {
    char pad[0x20];
    Holder* held;
    int vfunction7(int a);
};

// FUNCTION: 0x00939D00
int GASSuperObject::vfunction7(int a)
{
    return held->v6(a);
}
