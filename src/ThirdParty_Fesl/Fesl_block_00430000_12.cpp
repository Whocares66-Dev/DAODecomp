typedef struct
{
    char pad[0x74];
    int unk74;
} FeslState;
typedef struct
{
    virtual void f0();
    virtual void f4();
    virtual void f8();
    virtual void fC(void *, void *);
} FeslHandler;
typedef struct
{
    char pad[0x33c0];
    FeslHandler *unk33C0;
} FeslContext;
typedef struct
{
    char pad[0xc4];
    int unkC4;
    char padC8[0x2c];
    FeslContext *unkF4;
    void FUN_00430210();
} FeslManager;
extern FeslManager *DAT_00C1D9E4;
typedef struct
{
    int unk0;
    FeslState *unk4;
    int unk8[2];
    int unk10;
    bool unk14;
    void FUN_00431E50(int);
} FeslObject;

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

// From src/ThirdParty_Fesl/0x00431E50_FUN_00431E50.cpp
// Updates the state and dispatches the pending operation when available.
// FUNCTION: 0x00431E50
void FeslObject::FUN_00431E50(int unused)
{
    FeslState *state = unk4;
    FeslManager *manager = DAT_00C1D9E4;
    state->unk74 = 4;
    if (manager->unkC4)
    {
        FeslContext *context = manager->unkF4;
        context->unk33C0->fC(&unk10, context);
        manager->FUN_00430210();
        unk14 = false;
    }
    else
        unk14 = true;
}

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
