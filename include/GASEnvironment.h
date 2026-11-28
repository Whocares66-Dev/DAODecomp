#pragma once
#include "gfx/GMemory.h"
// Some includers still rename the former private copies of the log base.
#pragma push_macro("GFxLogBase")
#pragma push_macro("GFxLogConstants")
#undef GFxLogBase
#undef GFxLogConstants
#include "GFxLogBase.h"
#include "dao_vc8_intrin.h"
struct Value
{
    unsigned char type;
    char pad[15];
    void FUN_00983360();
};
struct Values
{
    Value values[4];
    __forceinline ~Values() throw()
    {
        int i = 4;
        Value *p = values + i;
        --i;
        do
        {
            --p;
            if (p->type >= 5)
                p->FUN_00983360();
        } while (--i >= 0);
    }
};
struct SingleValue
{
    Value value;
    __forceinline ~SingleValue() throw()
    {
        if (value.type >= 5)
            value.FUN_00983360();
    }
};
struct GFxArrayData
{
    void *data;
    int size, capacity;
    void FUN_00924320(unsigned);
    __forceinline ~GFxArrayData() throw()
    {
        FUN_00924320(0);
        if (data)
            GMemory::Free(data);
    }
};
struct Entry
{
    int a, b, c;
};
template <class T> struct GArrayDataBase
{
    T *data;
    int size, capacity;
    void FUN_00934B50(unsigned);
    __forceinline ~GArrayDataBase() throw()
    {
        FUN_00934B50(0);
        if (data)
            GMemory::Free(data);
    }
};
struct Data
{
    void *data;
    int size, capacity;
    void FUN_00951840(unsigned);
    __forceinline ~Data() throw()
    {
        FUN_00951840(0);
        if (data)
            GMemory::Free(data);
    }
};
struct State
{
    char pad[0x1c];
    void FUN_0096BCD0();
    __forceinline ~State() throw()
    {
        FUN_0096BCD0();
    }
};
struct FUN_00936CD0_Class
{
    int pad[8];
    void FUN_0096BC60();
    __forceinline ~FUN_00936CD0_Class() throw()
    {
        FUN_0096BC60();
    }
};
struct Array
{
    void *data;
    int size, capacity;
    void FUN_00936DD0(unsigned);
    __forceinline ~Array() throw()
    {
        FUN_00936DD0(0);
        if (data)
            GMemory::Free(data);
    }
};

class GASEnvironment : public GFxLogBase<GASEnvironment>, public GNewOverrideBase
{
  public:
    FUN_00936CD0_Class stack;
    Values values;
    GFxArrayData array;
    void *unk74;
    int unk78;
    volatile char unk7c;
    char pad7d[3];
    char unk80;
    char pad81[3];
    State state;
    int pad_a0;
    int unka4;
    Array other;
    GArrayDataBase<Entry> entries;
    SingleValue value;
    volatile int unkd0;
    char unkd4;
    char padd5[3];
    Data data;
    virtual bool IsVerboseActionErrors() const;
    void FUN_0096B440() throw();
    void FUN_0096B4F0() throw();
    GASEnvironment();
    ~GASEnvironment() throw();
    GASEnvironment *vfunction1(unsigned char flags);
};
#pragma pop_macro("GFxLogConstants")
#pragma pop_macro("GFxLogBase")

// Older includers use these spellings when including GASFnCall.h next.
#define FnCallLogBase GFxLogBase
#define GASFnCallLogBase GFxLogBase
