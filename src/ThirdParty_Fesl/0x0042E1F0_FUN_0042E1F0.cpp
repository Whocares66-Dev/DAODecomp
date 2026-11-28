#include <intrin.h>

struct FeslNode;

struct FeslList
{
    int unk0;
    FeslNode *unk4;
    FeslNode *unk8;
    FeslNode *unkC;
    FeslNode *unk10;
};

void __fastcall FUN_0041F450(FeslList *list);

struct Receiver
{
    FeslList list;
    void FUN_004241F0();
};

struct FeslObject
{
    void FUN_0041F070();
};

struct Block1
{
    virtual void v0(int);
    virtual void v4();
    virtual void v8(int);

    int unk4, unk8, unkC;
    char pad10[0x20];
    char unk30;
    char pad31[0x27];
    char unk58;
    char pad59[0x1f];
    char unk78;
    char pad79[9];
    char unk82;
};

struct Block2
{
    virtual void v0(int);
    virtual void v4();
    virtual void v8();
    virtual void vC();
    virtual void v10(int);

    int unk4, unk8, unkC;
    char pad10[0x20];
    char unk30;
    char pad31[0x1f];
    char unk50;
    char pad51[0x3f];
    char unk90;
    char pad91[0x3f];
    char unkD0;
    char padD1[0x3f];
    char unk110;
    char pad111[0xb];
};

struct Block3
{
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual void vC(int, int);

    int unk4, unk8, unkC, unk10, unk14, unk18;
    char pad1C[0x10];
    int unk2C, unk30;
};

struct FeslState
{
    int unk0;
    Block1 unk4;
    Block2 unk88;
    Block3 unk1A4;
    Receiver receiver;
    int unk1EC, unk1F0, unk1F4, unk1F8;
    volatile unsigned unk1FC, unk200;
    int unk204, unk208, unk20C, unk210, unk214, unk218;
    FeslObject unk21C;

    void FUN_0042E1F0(int a, int b, int c, int d, int e);
};

// Configures the FESL components, resets the receiver's lists and sets the
// default flags.
// FUNCTION: 0x0042E1F0
void FeslState::FUN_0042E1F0(int a, int b, int c, int d, int e)
{
    Block1 &first = unk4;
    first.v0(b);
    first.v8(a);
    first.unk4 = 0;
    first.unk58 = 0;
    first.unk30 = 0;
    first.unk78 = 0;
    first.unkC = 0;
    first.unk82 = 1;
    first.unk8 = 0;

    Block2 &second = unk88;
    second.unk4 = d;
    second.unk110 = 0;
    second.v0(c);
    second.unk30 = 0;
    second.v10(e);
    second.unk50 = 0;
    second.unk90 = 0;
    second.unkD0 = 0;
    second.unk8 = 0;
    second.unkC = 0;

    Block3 &third = unk1A4;
    third.unk4 = 0;
    third.vC(1, 3);
    third.unkC = 0x1fa0;
    third.unk14 = 0x80;
    third.unk10 = 0x400;
    third.unk18 = 0;
    third.unk2C = 4;
    third.unk30 = 0;

    FUN_0041F450(&receiver.list);
    receiver.FUN_004241F0();
    unk1F0 = 0;
    unk1F4 = 0;
    unk1FC = 0;
    unk1FC &= ~1u;
    unk1FC &= ~2u;
    unk1FC |= 4;
    unk1FC &= ~8u;

    unk200 = 0;
    _ReadWriteBarrier();
    unk200 |= 1;
    unk200 |= 2;
    unk200 |= 4;
    unk200 |= 8;

    unk20C = 0;
    unk208 = 0;
    unk214 = 0;
    unk210 = 0;
    unk218 = 1;
    _ReadWriteBarrier();
    unk21C.FUN_0041F070();
}
