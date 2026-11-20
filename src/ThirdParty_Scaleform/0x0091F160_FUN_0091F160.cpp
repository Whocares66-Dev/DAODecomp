#include <intrin.h>

class GRefCountBaseImpl {
public:
    volatile int vptr;
    int unk4, unk8, unkC;
    GRefCountBaseImpl();
    bool SetRefCountMode(unsigned int mode) throw();
};

int** __fastcall FUN_0090F280(int** p);
class GFxLoadStates {
public:
    static int vftable;
    GRefCountBaseImpl base;
    volatile int unk10, unk14, unk18, unk1C, unk20, unk24;
    volatile int unk28, unk2C, unk30, unk34, unk38;
    int unk3C;
    int* unk40;
    volatile unsigned char unk44;
    int unk48, unk4C, unk50;
    GFxLoadStates();
};

// FUNCTION: 0x0091F160
GFxLoadStates::GFxLoadStates()
{
    base.vptr = (int)&GFxLoadStates::vftable;
    _ReadWriteBarrier();
    unk10 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
    unk30 = 0;
    unk34 = 0;
    unk38 = 0;
    FUN_0090F280((int**)((char*)&unk40 + (unk3C = 0)));
    unk44 = 0;
    _ReadWriteBarrier();
    unk48 = 0;
    unk4C = 0;
    unk50 = 0;
    base.SetRefCountMode(1);
}
