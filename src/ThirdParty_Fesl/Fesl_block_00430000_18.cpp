
struct FeslInner
{
    void FUN_00432220(void *);
};
struct FeslVirtual
{
    virtual void f0();
    virtual void f4();
    virtual void f8();
    virtual void fC();
    virtual void f10();
    virtual void f14();
};
struct FeslData
{
    char pad0[0x24];
    FeslVirtual *unk24;
    char pad28[0x54];
    struct FeslNested *unk7C;
};
struct FeslNested
{
    char pad0[0x10];
    FeslInner unk10;
};
struct FeslWrapper
{
    int unk0;
    FeslData *unk4;
};

// From src/ThirdParty_Fesl/0x00433340_FUN_00433340.cpp
// Forwards an argument to a nested object and invokes a virtual callback.
// FUNCTION: 0x00433340
void __fastcall FUN_00433340(FeslWrapper *self, void *, void *arg)
{
    if (self->unk4)
    {
        self->unk4->unk7C->unk10.FUN_00432220(arg);
        self->unk4->unk24->f14();
    }
}
