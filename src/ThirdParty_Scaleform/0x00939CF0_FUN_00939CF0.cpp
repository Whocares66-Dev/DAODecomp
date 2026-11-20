struct Inner {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual int v12(int);
};
struct HolderBase { virtual void b0(); int a, b, c; };
struct Holder : HolderBase, Inner {};
struct GASSuperObject {
    char pad[0x20];
    Holder* held;
    int vfunction13(int);
};
// FUNCTION: 0x00939CF0
int GASSuperObject::vfunction13(int x) { return held->v12(x); }
