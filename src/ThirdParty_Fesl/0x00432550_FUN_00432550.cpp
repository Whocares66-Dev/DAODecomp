struct FeslTarget {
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
    virtual void Forward(int arg);
};

struct FeslInner {
    char pad[0x24];
    FeslTarget* target;
};

struct FeslHolder {
    int unk0;
    FeslInner* inner;
    // Forwards the argument to virtual slot 11 of the inner object's target, if any.
    void FUN_00432550(int arg);
};

// FUNCTION: 0x00432550
void FeslHolder::FUN_00432550(int arg)
{
    FeslInner* i = inner;
    if (i != 0)
        i->target->Forward(arg);
}
