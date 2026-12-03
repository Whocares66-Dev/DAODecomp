// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
struct FeslState
{
    int pad[29];
    int unk74;
};
struct Param
{
    int unk00;
    int unk04;
};
struct FeslObject
{
    int pad00;
    FeslState *state;
    int pad08[2];
    int unk10;
    unsigned char active;
    void *FUN_00432D10(Param *param);
};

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

// From src/ThirdParty_Fesl/0x00432D10_FUN_00432D10.cpp
// Sets the state and copies the selected parameter value.
// FUNCTION: 0x00432D10
void *FeslObject::FUN_00432D10(Param *param)
{
    FeslState *s = state;
    if (param != 0)
    {
        s->unk74 = 3;
        active = 1;
        Param *selected = param->unk00 == 1 ? param : 0;
        unk10 = selected->unk04;
        return selected;
    }
    else
    {
        s->unk74 = 3;
        active = 1;
        unk10 = 0;
        return s;
    }
}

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
