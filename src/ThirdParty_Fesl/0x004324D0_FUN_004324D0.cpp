struct FeslTarget {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void Forward(int, int);
};
struct FeslInner { char pad[0x24]; FeslTarget* target; };
struct FeslHolder {
    int unk0; FeslInner* inner;
    void FUN_004324D0(int, int);
};
// Forwards two arguments to the inner target's virtual function when present.
// FUNCTION: 0x004324D0
void FeslHolder::FUN_004324D0(int a, int b) {
    FeslInner* i = inner;
    if (i != 0) i->target->Forward(a, b);
}

