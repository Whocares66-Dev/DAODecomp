#include <windows.h>

class GFxStream {
public:
    int unk4, unk8, unkC;
    int* unk10;
    int unk14;
    LONG* unk18;
    int unk1C[5];
    int unk30, unk34, unk38;
    int* unk3C;
    virtual ~GFxStream() throw();
    void FUN_00915BA0(int, int, int) throw();
    GFxStream(int*, int, int);
};

int** __fastcall FUN_0090F280(int**) throw();

class GFxStreamExt {
public:
    GFxStream base;
    char pad40[0x204];
    int unk244;
    int unk248;
    char pad24C[0x10];
    float unk25C;
    int unk260;
    int unk264;
    int unk268;
    int unk26C;
    int unk270;
    unsigned short unk274;
    char pad276[2];
    int unk278;
    int* unk27C;
    int* unk280;

    GFxStreamExt();
};

// FUNCTION: 0x00913D00
GFxStreamExt::GFxStreamExt() : base(0, 0, 0) {
    unk25C = 1.0f;
    unk244 = 0;
    unk248 = -1;
    unk264 = 0;
    FUN_0090F280((int**)&unk27C);
    FUN_0090F280((int**)&unk280);
    unk268 = 0;
    unk270 = 0;
    unk26C = 0;
    unk278 = 0;
    unk274 = 0;
    unk260 = 1;
}
