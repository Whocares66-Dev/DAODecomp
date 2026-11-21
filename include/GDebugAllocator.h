#pragma once
class GDebugAllocator {
public:
    virtual ~GDebugAllocator() {}
    virtual void Free(int, int, int, int, int);
    virtual int* vfunction3(int*, int, int, int, int);
    virtual int* vfunction4(int*, int, int, int, int, int);
    virtual void FUN_0041B4E0(int, int, int, int, int);
    virtual int* FUN_0041B750(int, int, int, int, int, int, int);
    virtual void FUN_0041B2D0();
    virtual void vfunction8();
    static void FUN_00AD52D0();
    static void FUN_00AD5B90();
    static int vftable;
};
namespace GUI { class GDebugAllocator; }

