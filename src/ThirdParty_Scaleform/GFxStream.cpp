#include "../../include/GFxStream.h"

class GMemory { public: static void __stdcall Free(void*); };

extern "C" void _ReadWriteBarrier();

int** __fastcall FUN_0090F280(int**) throw();

struct StreamData18 { int pad0[6]; int unk18; int unk1C; int unk20; int unk24; int unk28; int unk2C; int unk30; int unk34; int unk38; };

struct DataCtor { int pad0[6]; int FUN_0090F280() throw(); };

// From src/ThirdParty_Scaleform/0x00915B60_FUN_00915B60.cpp
// FUNCTION: 0x00915B60
GFxStream::~GFxStream() throw() {
    LONG* p = unk18;
    if (InterlockedExchangeAdd(p + 2, -1) - 1 == 0)
        GMemory::Free(p);
    if (unk10) {
        typedef void (__fastcall *Release)(int*, int);
        ((Release)((int*)unk10[2])[1])(unk10, 0);
    }
}

// From src/ThirdParty_Scaleform/0x00915EA0_FUN_00915EA0.cpp
// FUNCTION: 0x00915EA0
GFxStream::GFxStream(int* a, int b, int c) {
 _ReadWriteBarrier();
 unk10 = 0;
 FUN_0090F280((int**)&unk18);
 unk34 = (int)&unk3C;
 unk38 = 0x200;
 FUN_00915BA0((int)a, b, c);
}

// From src/ThirdParty_Scaleform/0x00915EF0_FUN_00915EF0.cpp
// FUNCTION: 0x00915EF0 GFxStream::`scalar deleting destructor'

// From src/ThirdParty_Scaleform/0x00915F10_FUN_00915F10.cpp
// FUNCTION: 0x00915F10
GFxStream::GFxStream(int a, int b, int c, int d) {
    _ReadWriteBarrier();
    unk10 = 0;
    ((DataCtor*)((char*)this + 0x18))->FUN_0090F280();
    unk34 = a;
    if (a != 0) unk38 = b; else unk38 = 0;
    FUN_00915BA0(0, c, d);
    unk2C = unk38;
    unk30 = unk38;
}

