struct FeslTarget {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
};
struct FeslInner {
    char pad[0x24];
    FeslTarget* target;
};
struct FeslOuter {
    int unk0;
    FeslInner* inner;
    void FUN_00432490();
};

// Forwards to virtual slot 7 of the target when the inner object exists.
// FUNCTION: 0x00432490
void FeslOuter::FUN_00432490()
{
    FeslInner* p = inner;
    if (p != 0)
        p->target->v7();
}
