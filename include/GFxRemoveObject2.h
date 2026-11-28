#pragma once
#include <new>
struct Value4
{
    int value;
    Value4(const Value4 &rhs) : value(rhs.value)
    {
    }
};
struct Receiver
{
    void FUN_00965110(int, Value4);
};
#include "GRenderer.h"
class GFxCharacter
{
  public:
    void FUN_0094D950(GRenderer::Cxform *, void *, int);
};
struct Arg
{
    int value;
    Arg()
    {
    }
    Arg(const Arg &a) : value(a.value)
    {
    }
    Arg &operator=(int v)
    {
        value = v;
        return *this;
    }
};
class GFxContext
{
  public:
    GFxCharacter *FUN_00967120(GRenderer::Cxform *, int *, int, Arg, int);
};
struct Context;
#include "GASExecuteTag.h"
class GFxRemoveObject2 : public GASExecuteTag
{
  public:
    static void __stdcall FUN_00911B20(Context *, int *);
    virtual void NoOp_4(void *);
    virtual void vf0C(void *);
    virtual void vf10(void *, int);
    virtual bool vf14();
    void FUN_0094DAD0(void *, int);
    GFxRemoveObject2()
    {
        unk8 = 0x40000;
        unk4 = -1;
    }

    int unk4;
    Arg unk8;
};
