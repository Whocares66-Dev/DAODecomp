#pragma once
#include <windows.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class GFxLogConstants {};
template<class T> class GFxLogBase : public GFxLogConstants { public: GFxLogBase() throw() {} virtual ~GFxLogBase() throw() {} virtual bool vf04() { return true; } };
class GFxStream : public GFxLogBase<GFxStream> {
public:
    int unk4, unk8, unkC;
    int* unk10;
    int unk14;
    LONG* unk18;
    int unk1C, unk20, unk24, unk28, unk2C, unk30, unk34, unk38;
    int* unk3C;
    virtual ~GFxStream() throw();
    void FUN_00915BA0(int, int, int) throw();
    GFxStream(int*, int, int);
    GFxStream(int, int, int, int);
};



