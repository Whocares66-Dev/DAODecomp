struct FeslTarget {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void Forward(int arg);
};
struct FeslInner { char pad[0x24]; FeslTarget* target; };
struct FeslHolder {
    int unk0; FeslInner* inner;
    void FUN_00432530(int arg);
};
// Forwards an argument to the target's virtual slot 10 when the inner object exists.
// FUNCTION: 0x00432530
void FeslHolder::FUN_00432530(int arg) {
    FeslInner* i = inner;
    if (i != 0) i->target->Forward(arg);
}
