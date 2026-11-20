struct FeslTarget {
    virtual void unk0();
    virtual void Call(int a, int b);
};

struct FeslHolder {
    int unk0;
    FeslTarget* target;
    void FUN_00431E40();
};

// FUNCTION: 0x00431E40
void FeslHolder::FUN_00431E40()
{
    target->Call(0xc, 0);
}
