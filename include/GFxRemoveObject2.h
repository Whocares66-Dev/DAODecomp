#pragma once
#include <new>
struct Value4 { int value; Value4(const Value4& rhs) : value(rhs.value) {} };
struct Receiver { void FUN_00965110(int, Value4); };
class GRenderer { public: class Cxform { public: float data[8]; Cxform(); }; };
class GFxCharacter { public: void FUN_0094D950(GRenderer::Cxform*, void*, int); };
struct Arg { int value; Arg() {} Arg(const Arg& a) : value(a.value) {} Arg& operator=(int v) { value = v; return *this; } };
class GFxContext { public: GFxCharacter* FUN_00967120(GRenderer::Cxform*, int*, int, Arg, int); };
struct Context;
class GASExecuteTag { public: virtual ~GASExecuteTag() {} virtual void vfunction2(Receiver*); virtual void FUN_009100C0(void*, int); virtual void vf0C(); virtual void FUN_0094EE90(GFxContext*, int); virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20(); };
class GFxRemoveObject2 : public GASExecuteTag {
public:
    static void __stdcall FUN_00911B20(Context*, int*);
    virtual void vfunction2(Receiver* receiver);
    virtual void vf0C();
    virtual void FUN_0094EE90(GFxContext*, int);
    virtual void vf14();
    void FUN_0094DAD0(void*, int);
    GFxRemoveObject2() { unk8 = 0x40000; unk4 = -1; }

    int unk4;
    Arg unk8;
};

