#include <intrin.h>

struct Unnamed {
    unsigned int unk0;
    unsigned short unk4;
    unsigned short unk6;
    void FUN_00990840(float value);
};
// Stores a fixed-point value and its fractional flag.

struct ScaleformObject {
    unsigned flags;
    char pad04[0x16];
    unsigned short unk1A;
    char pad1C[0xa];
    unsigned short unk26;
    void FUN_009908E0(float value);
};
// Converts a float into one of two fields selected by the high flag bit.

struct Arg { unsigned value; };
unsigned __fastcall FUN_009AF500(void*);
void __fastcall FUN_009AF570(void*, Arg, float);
// Converts an unsigned result to a negated float and forwards it.

struct FUN_00990B20 {
    char pad0[0x1c];
    void* ptr;
    void Update(int, int, int, int);
};

#pragma intrinsic(_ReadWriteBarrier)
// Computes the difference between values selected by the high flag bit.

struct FUN_00990CD0_data {
    int pad[76];
    unsigned char unk130;
    unsigned char unk131;
    volatile unsigned char unk132;
    unsigned char unk133;
    unsigned char unk134;
    unsigned char unk135;
    unsigned char unk136;
    unsigned char unk137;
    unsigned short unk138;
    unsigned short unk13A;
    unsigned short unk13C;
    unsigned short unk13E;
    unsigned int unk140;
    __forceinline FUN_00990CD0_data()
        : unk130(0), unk131(0), unk132(16), unk133(128),
          unk134(64), unk135(64), unk136(16), unk137(255),
          unk138(450), unk13A(80), unk13C(57), unk13E(57), unk140(0) {}
};
// Resets the text filter fields at offsets 0x130 through 0x140 to defaults.

struct ScaleformUnknown {
    int vptr;
    unsigned unk04;
    int FUN_00985120();
};

struct ScaleformWrapper {
    int pad00[7];
    ScaleformUnknown* unk1C;
    int FUN_00990D40();
};

// From src/ThirdParty_Scaleform/0x00990840_FUN_00990840.cpp
// FUNCTION: 0x00990840
void Unnamed::FUN_00990840(float value) {
    if (value < 256.0f) {
        unsigned int scaled = (unsigned int)(value * 16.0);
        if (scaled & 15) {
            unk6 |= 16;
            unk4 = (unk4 & 0xf000) | ((unsigned short)scaled & 0xfff);
            return;
        }
    }
    unk6 &= ~16;
    unk4 = (unk4 & 0xf000) | ((unsigned short)(int)value & 0xfff);
}

// From src/ThirdParty_Scaleform/0x009908E0_FUN_009908E0.cpp
// FUNCTION: 0x009908E0
void ScaleformObject::FUN_009908E0(float value)
{
    if ((unsigned char)(flags >> 31) & 1)
        unk1A = (unsigned short)value;
    else
        unk26 = (unsigned short)value;
}

// From src/ThirdParty_Scaleform/0x00990990_FUN_00990990.cpp
// FUNCTION: 0x00990990
void __fastcall FUN_00990990(void* self, void*, unsigned value) {
    unsigned result = FUN_009AF500(self);
    volatile float converted = -(float)result;
    Arg arg = { value };
    FUN_009AF570(self, arg, converted);
}

// From src/ThirdParty_Scaleform/0x009909F0_FUN_009909F0.cpp
// FUNCTION: 0x009909F0
int __fastcall FUN_009909F0(unsigned char* param_1)
{
    int result = 1;
    if ((param_1[0x2a] & 1) == 0 || *(int*)(param_1 + 0x20) != 3)
        result = 0;
    return result;
}

// From src/ThirdParty_Scaleform/0x00990B20_FUN_00990B20.cpp
// FUNCTION: 0x00990B20
void FUN_00990B20::Update(int, int, int, int) {
    if (ptr) *(unsigned char*)((char*)ptr + 0x18) = 1;
}

// From src/ThirdParty_Scaleform/0x00990BD0_FUN_00990BD0.cpp
// FUNCTION: 0x00990BD0
int FUN_00990BD0(float x) { return (int)x; }

// From src/ThirdParty_Scaleform/0x00990BE0_FUN_00990BE0.cpp
// FUNCTION: 0x00990BE0
int FUN_00990BE0(float value)
{
    int rounded = (int)(value + 0.5);
    return (rounded / 20) * 20;
}

// From src/ThirdParty_Scaleform/0x00990C10_FUN_00990C10.cpp
// FUNCTION: 0x00990C10
int FUN_00990C10(int value) { return value * 20; }

// From src/ThirdParty_Scaleform/0x00990C20_FUN_00990C20.cpp
// FUNCTION: 0x00990C20
float __fastcall FUN_00990C20(int* p) {
    unsigned char flag = ((unsigned)*p >> 31) & 1;
    volatile int a = flag ? *(unsigned short*)((char*)p + 0x16) : p[6];

    if (flag) {
        volatile float b = (float)*(unsigned short*)((char*)p + 0x1a);
        return (float)(int&)a - b;
    }
    volatile float b = (float)*(unsigned short*)((char*)p + 0x26);
    return (float)(int&)a - b;
}

// From src/ThirdParty_Scaleform/0x00990CD0_FUN_00990CD0.cpp
// FUNCTION: 0x00990CD0
void __fastcall FUN_00990CD0(FUN_00990CD0_data* self) {
    self->FUN_00990CD0_data::FUN_00990CD0_data();
}

// From src/ThirdParty_Scaleform/0x00990D40_FUN_00990D40.cpp
// FUNCTION: 0x00990D40
int ScaleformWrapper::FUN_00990D40() {
    if (unk1C != 0 && (unsigned)((ScaleformUnknown*)((char*)unk1C + 0x1c))->FUN_00985120() > 0)
        return 1;
    return 0;
}
