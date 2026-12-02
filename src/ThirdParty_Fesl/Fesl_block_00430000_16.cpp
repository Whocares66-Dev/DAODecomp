// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR-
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
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void Slot21();
};
struct FeslInner
{
    char pad[0x24];
    FeslTarget *target;
};
struct FeslOuter
{
    int unk0;
    FeslInner *inner;
    void FUN_00432680();
};

// Its table never survives in the exe (0x00432A00 overwrites it at once).
struct FeslBase
{
    virtual void vf00() = 0;
    int unk04, unk08, unk0C;
    FeslBase(int value)
    {
        unk04 = value;
        unk08 = -1;
        unk0C = 0;
    }
};
struct FeslObject : FeslBase
{
    virtual void vf00();
    int unk10, unk14;
    unsigned char unk18;
    char pad19[0x98 - 0x19];
    unsigned char unk98;
    char pad99[0xB8 - 0x99];
    unsigned char unkB8;
    char padB9[0x4B8 - 0xB9];
    unsigned char unk4B8;
    int unk4BC;
    unsigned char unk4C0;
    char pad4C1[3];
    unsigned char unk4C4;
    FeslObject(int value);
};

// From src/ThirdParty_Fesl/0x00432680_FUN_00432680.cpp
// Forwards to virtual slot 21 of the target held by the inner object, if
// present.
// FUNCTION: 0x00432680
void FeslOuter::FUN_00432680()
{
    FeslInner *p = inner;
    if (p != 0)
        p->target->Slot21();
}

// From src/ThirdParty_Fesl/0x00432A00_FUN_00432A00.cpp
// FUNCTION: 0x00432A00
FeslObject::FeslObject(int value) : FeslBase(value)
{
    unk10 = 4;
    unk14 = 2;
    unk18 = 0;
    unk98 = 0;
    unkB8 = 0;
    unk4B8 = 0;
    unk4C0 = 0;
    unk4BC = 0;
    unk4C4 = 0;
}
