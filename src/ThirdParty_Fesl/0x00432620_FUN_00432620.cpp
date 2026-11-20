struct FeslTarget {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void Forward(int arg);
};
struct FeslInner { char pad[0x24]; FeslTarget* target; };
struct FeslHolder {
    int unk0;
    FeslInner* inner;
    void FUN_00432620(int arg);
};
// Forwards the argument to virtual slot 18 of the inner object's target when present.
// FUNCTION: 0x00432620
void FeslHolder::FUN_00432620(int arg)
{
    FeslInner* i = inner;
    if (i != 0)
        i->target->Forward(arg);
}
