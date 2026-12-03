// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
struct FeslTarget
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
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void Forward(int arg);
};
struct FeslInner
{
    char pad[0x24];
    FeslTarget *target;
};
struct FeslHolder
{
    int unk0;
    FeslInner *inner;
    void FUN_00432600(int arg);
};

// From src/ThirdParty_Fesl/0x00432600_FUN_00432600.cpp
// Forwards the argument to virtual slot 17 of the inner object's target, if
// present.
// FUNCTION: 0x00432600
void FeslHolder::FUN_00432600(int arg)
{
    FeslInner *i = inner;
    if (i != 0)
        i->target->Forward(arg);
}
