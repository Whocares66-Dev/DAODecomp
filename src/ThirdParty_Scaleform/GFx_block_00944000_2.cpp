#include "GFxPathAllocator.h"

void __stdcall FUN_009448A0(int a, int b);
void __fastcall FUN_00945E70(unsigned*);
void FUN_00946CF0();

typedef struct {
    char pad0[0x20];
    unsigned char unk20;
    char pad21[0xb];
    int unk2C, unk30;
    char pad34[0x20];
    int unk54, unk58, unk5C, unk60, unk64, unk68;
    void FUN_00944C90();
} Data;
typedef struct {
    Data* unk0;
    int unk4;
    void FUN_009459B0(int* out);
} Context;
// Reads coordinate values and advances the underlying stream.

struct GFxShapeNoStyles {
    int pad0[0x40 / 4];
    unsigned unk40;
    unsigned unk44;
    void vfunction19(unsigned* param1, unsigned* param2);
};

// Gets the two style-related values when output pointers are provided.

struct Source {
    char pad0[0x2c];
    unsigned flags;
    char pad30[0x0c];
    unsigned value3c;
    unsigned value40;
    unsigned value44;
    unsigned value48;
};

struct Target {
    Source* source;
    unsigned value4;
    unsigned value8;
    unsigned valuec;
    unsigned value10;
    unsigned value14;
    unsigned value18;
    unsigned value1c;
    float value20;
    Target(Source* s);
};

char __fastcall FUN_00944420(const char* value);
struct Value { int pad[3]; int a, b, c; };
struct Arg { char pad[0x1c]; int kind; char pad20[8]; Value** value; };
struct Obj {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual char* f10(int*);
 char pad[0x28]; unsigned char flags;
 int FUN_009461D0(Arg* arg);
 __forceinline void Select(Arg*& arg, int& result);
};
__forceinline void Obj::Select(Arg*& arg, int& result) {
 Value* v = *arg->value;
 int b = v->b;
 int a = v->a;
 if ((a < 0) != (b < 0) && v->c < 0) {
 if (a < 0) a = b;
 arg = 0;
 char* data = f10((int*)&arg);
 if (a < (int)arg && !FUN_00944420(data + a * 40)) { result = -1; return; }
 result = a;
 }
}
// Selects a nonnegative index when exactly one of two values is negative.

struct ScaleformState {
 char pad[12]; int x0,y0,x1,y1; char pad1[24]; unsigned char bits;
 void FUN_00946840(int x,int y,unsigned n);
};
// Updates coordinates and the number of bits required to encode them.

struct GFxConstShapeNoStyles {
    int pad0[12];
    int unk30;
    void vfunction19(int a, int b);
};
void FUN_00945A70(int shapeData, int a, int b);

struct ScaleformObject {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    int pad[7];
    unsigned char state;
    void FUN_00944C90();
    void FUN_00946A30();
};


// Repeats the wrapped operation until its state changes from 3.

extern float DAT_00B4C0F4;

struct ScaleformSettings00947160 {

    volatile float value0;
    volatile float value4;
    volatile unsigned value8;
    volatile unsigned valueC;
    volatile unsigned value10;
    volatile unsigned value14;
    volatile unsigned value18;
    volatile unsigned value1C;
    volatile unsigned value20;
    volatile unsigned value24;
    volatile unsigned value28;
    volatile unsigned value2C;
    volatile unsigned value30;
    volatile unsigned value34;
    volatile unsigned value38;
    volatile float value3C;
    volatile float value40;
    volatile float value44;
    volatile float value48;
    volatile unsigned char value4C;
};

// Initializes the 0x4d-byte Scaleform settings record with defaults.

// From src/ThirdParty_Scaleform/0x00945E10_FUN_00945E10.cpp
// FUNCTION: 0x00945E10
Target::Target(Source* s) {
    source = s;
    value4 = s->value3c;
    value8 = s->value3c;
    valuec = s->value40;
    value10 = s->value44;
    value14 = s->value48;
    value18 = 0;
    value1c = s->value40;
    volatile float temp;
    if (s->flags & 2)
        temp = 0.05000000074505806f;
    else
        temp = 1.0f;
    value20 = temp;
}

// From src/ThirdParty_Scaleform/0x009461D0_FUN_009461D0.cpp
// FUNCTION: 0x009461D0
int Obj::FUN_009461D0(Arg* arg) {
 int result = -1;
 if ((flags & 0x40) && arg->kind == 1) Select(arg, result);
 return result;
}

// From src/ThirdParty_Scaleform/0x00947120_FUN_00947120.cpp
// FUNCTION: 0x00947120
void __fastcall FUN_00947120(unsigned* p) {
    if (p[6] < p[7]) {
        unsigned char* __restrict data = (unsigned char*)p[1];
        if ((*data & 7) == 0) {
            ++data;
            ++(volatile unsigned&)p[6];
            p[1] = (unsigned)data;
            FUN_00945E70(p);
            return;
        }
        FUN_00946CF0();
        ++(volatile unsigned&)p[6];
        FUN_00945E70(p);
    }
}

// From src/ThirdParty_Scaleform/0x00947160_FUN_00947160.cpp
// FUNCTION: 0x00947160
ScaleformSettings00947160* __fastcall FUN_00947160(ScaleformSettings00947160* p)
{
    p->value0 = 1.0f;
    p->value4 = DAT_00B4C0F4;
    p->value8 = 0;
    p->valueC = 0;
    p->value10 = 0;
    p->value14 = 0;
    p->value18 = 0x100;
    p->value1C = 0;
    p->value20 = 0;
    p->value24 = 0;
    p->value28 = 0;
    p->value2C = 0x40;
    p->value3C = 1.0f;
    p->value40 = 1.0f;
    p->value30 = 0;
    p->value34 = 0x7fffffff;
    p->value44 = 0.0f;
    p->value38 = 0x80000001;
    p->value48 = 0.0f;
    p->value4C = 0;
    return p;
}
