#include <windows.h>

namespace GMemory {
    void* __stdcall Alloc(unsigned int size) throw();
    void __stdcall Free(void* ptr) throw();
}

struct Data {
    unsigned length;
    unsigned capacity;
    volatile long refs;
    char text[1];
};

int** __fastcall FUN_0090F280(int** p) throw();

struct RCPtr {
    Data* data;
    RCPtr() throw() { FUN_0090F280((int**)&data); }
    RCPtr(const char* s) throw() { FUN_0090F2A0(s); }
    RCPtr* FUN_0090F2A0(const char* s) throw();
    ~RCPtr() throw() {
        Data* d = data;
        if (InterlockedExchangeAdd(&d->refs, -1) - 1 == 0) {
            GMemory::Free(d);
        }
    }
};

struct FUN_0097B320_t;

struct SmartPtr {
    FUN_0097B320_t* p;
    SmartPtr() : p(0) {}
};

struct Sub18 {
    char unk18;
    char pad19[3];
    bool flag;
    Sub18() : flag(false) {}
};

struct Sub16 {
    int pad[3];
    bool flag;
    Sub16() : flag(false) {}
};

struct Sub40 {
    int pad[3];
    int a;
    Sub40() : a(0) {}
};

struct Sub50 {
    bool b;
    char pad[15];
    Sub50() : b(false) {}
};

struct Sub60 {
    int a;
    char pad[4];
    Sub60() : a(0) {}
};

struct FUN_0094F470_t {
    int unk0;
    int unk4;
    int unk8;
    RCPtr unkC;
    int unk10;
    SmartPtr unk14;
    Sub18 sub18;
    Sub16 sub20;
    Sub16 sub30;
    Sub40 sub40;
    Sub50 sub50;
    Sub60 sub60;

    void* operator new(unsigned int sz) throw() { return GMemory::Alloc(sz); }

    void FUN_0094F360(int a, FUN_0097B320_t* b, int c, const RCPtr& d, int e, unsigned char f) throw();
    FUN_0094F470_t(int a, const RCPtr& b, int c, bool d, char e) throw();

    __forceinline FUN_0094F470_t(int a, FUN_0097B320_t* b, int c, const RCPtr& d, int e, unsigned char f) throw()
    {
        FUN_0094F360(a, b, c, d, e, f);
    }
};

struct Outer {
    char pad0[0x1a8];
    int unk1a8;
};

struct Inner {
    Outer* FUN_0099ADB0() throw();
};

struct Param1 {
    char pad0[0x6c];
    Inner inner;
    FUN_0097B320_t* FUN_0097DC20() throw();
};

struct TargetVtbl {
    void* fn0;
    void (__fastcall *fn4)(void*, int);
};

struct Target {
    int pad0[2];
    TargetVtbl* vtbl;
};

struct Sub10 {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual Target* vf0C(int);
};

struct ThisClass {
    char pad0[0x10];
    Sub10 sub10;
    void FUN_00954080(FUN_0094F470_t* p);
    void FUN_0094D510(FUN_0094F470_t* p);
    void FUN_00954610(Param1* param_1, const char* param_2, int param_3);
};

// FUNCTION: 0x00954610
void ThisClass::FUN_00954610(Param1* param_1, const char* param_2, int param_3) {
    if (param_1 == 0) {
        return;
    }
    Outer* outer = param_1->inner.FUN_0099ADB0();
    FUN_0094F470_t* p;
    int id = outer ? outer->unk1a8 : -1;
    if (id == -1) {
        p = new FUN_0094F470_t(4, param_1->FUN_0097DC20(), -1, RCPtr(param_2), param_3, 0);
    } else {
        p = new FUN_0094F470_t(id, RCPtr(param_2), param_3, true, 0);
    }
    if (p != 0) {
        Target* t = sub10.vf0C(0x16);
        if (t != 0) {
            t->vtbl->fn4(t, 0);
            FUN_00954080(p);
            return;
        }
        FUN_0094D510(p);
    }
}
