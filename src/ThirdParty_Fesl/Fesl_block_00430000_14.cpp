// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
typedef struct
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
} FeslInterface;

typedef struct
{
    char pad0[0x24];
    FeslInterface *unk24;
} FeslData;

typedef struct
{
    int unk0;
    FeslData *unk4;
    void FUN_004324F0();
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
    virtual void v17();
    virtual void v18();
    virtual void Slot19();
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
    void FUN_00432640();
};

// From src/ThirdParty_Fesl/0x004324F0_FUN_004324F0.cpp
// Calls slot 0x10 on the interface at offset 0x24 when the data exists.
// FUNCTION: 0x004324F0
void FeslObject::FUN_004324F0()
{
    FeslData *data = unk4;
    if (data)
        data->unk24->vf10();
}

// From src/ThirdParty_Fesl/0x00432640_FUN_00432640.cpp
// Forwards to virtual slot 19 of the target held by the inner object, if
// present.
// FUNCTION: 0x00432640
void FeslOuter::FUN_00432640()
{
    FeslInner *p = inner;
    if (p != 0)
        p->target->Slot19();
}
