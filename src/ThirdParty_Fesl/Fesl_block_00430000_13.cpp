// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
typedef void (*Callback)();
void FUN_00437b80();
void __fastcall FUN_00438090(int *, int, Callback, int);
struct FeslObject;
struct FeslVtable
{
    void *unk0;
    void *unk4;
    int(__thiscall *unk8)(FeslObject *);
};
struct FeslState
{
    char pad0[0x130];
    int unk130;
};
struct FeslObject
{
    FeslVtable *vtable;
    FeslState *unk4;
    char pad8[0x40];
    int unk48;
};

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
    virtual void v17();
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
    void FUN_00432620(int arg);
};

// From src/ThirdParty_Fesl/0x00432400_FUN_00432400.cpp
// Updates the stored value and registers its callback when it changes.
// FUNCTION: 0x00432400
void __fastcall FUN_00432400(FeslObject *self, int, int value)
{
    if (self->vtable->unk8(self) != 5 && self->unk4 && value != self->unk4->unk130)
    {
        self->unk4->unk130 = value;
        ((void(__thiscall *)(int *, Callback, int))FUN_00438090)(&self->unk48, FUN_00437b80, value);
    }
}

// From src/ThirdParty_Fesl/0x00432620_FUN_00432620.cpp
// Forwards the argument to virtual slot 18 of the inner object's target when
// present.
// FUNCTION: 0x00432620
void FeslHolder::FUN_00432620(int arg)
{
    FeslInner *i = inner;
    if (i != 0)
        i->target->Forward(arg);
}
