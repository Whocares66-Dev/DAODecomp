#pragma once
#include "gfx/GRefCount.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
template <class T> struct GArrayDataBase
{
    void Clear();
};
void __fastcall FUN_009D1890(unsigned *, void *, unsigned);
void __fastcall FUN_009D38E0(unsigned *, void *, unsigned);
void __fastcall FUN_009D3A40(unsigned *, void *, unsigned);
void __fastcall FUN_009E33D0(void *);
struct GFxArrayData
{
    void *data;
    void FUN_009D1930(unsigned);
};
struct Array1
{
    unsigned *data;
    volatile int a, b;
    ~Array1() throw()
    {
        ((void(__thiscall *)(unsigned *, unsigned))FUN_009D38E0)((unsigned *)this, 0);
        if (data)
            GMemory::Free(data);
    }
};
struct Array2
{
    int data, a, b;
    ~Array2() throw()
    {
        ((void(__thiscall *)(unsigned *, unsigned))FUN_009D3A40)((unsigned *)this, 0);
        if (data)
            GMemory::Free((void *)data);
    }
};
struct Array3
{
    int unk0;
    volatile int unk4, unk8;
    int unkC;
    Array3 *FUN_009E3730(int, int);
    ~Array3() throw()
    {
        FUN_009E33D0(this);
    }
};
struct Heap
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void release(void *, int);
};
struct Ref
{
    Heap *heap;
    int x;
    __forceinline void clear()
    {
        if (heap)
            heap->release(this, 1);
        heap = 0;
        x = 0;
    }
};
struct Array4
{
    unsigned *data;
    int a, b;
    ~Array4() throw()
    {
        ((void(__thiscall *)(unsigned *, unsigned))FUN_009D1890)((unsigned *)this, 0);
        if (data)
            GMemory::Free(data);
    }
};
class GFxMeshSet : public GNewOverrideBase
{
  public:
    virtual ~GFxMeshSet() throw();
    GFxMeshSet *vfunction1(unsigned char flags);
    GFxMeshSet(float a, float b, unsigned char c, unsigned char d) throw();
    volatile float unk4, unk8;
    float unkC, unk10;
    unsigned char unk14, unk15, unk16, unk17, unk18;
    char pad19[3];
    Array1 array1;
    Array2 array2;
    Array3 data34;
    Ref ref;
    Array4 array4;
    void *p58;
    int p5c;
    GArrayDataBase<int> *p60;
    GFxArrayData *p64;
};
