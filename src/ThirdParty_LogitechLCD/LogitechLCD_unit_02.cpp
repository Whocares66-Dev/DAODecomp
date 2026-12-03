class CLCDBase
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual int *GetAddress_0x4();
    int FUN_00897DF0();
};

// Returns the value at the address supplied by virtual slot 0x20.
// From src/ThirdParty_LogitechLCD/0x00897DF0_FUN_00897DF0.cpp
// FUNCTION: 0x00897DF0
int CLCDBase::FUN_00897DF0()
{
    return *GetAddress_0x4();
}

#include <intrin.h>
extern int DAT_00C3FAD4;
struct LcdFunctions;
extern LcdFunctions *DAT_00C4DAE4;
extern int FUN_00908ED7();
// Initializes the LCD interface when available.
// From src/ThirdParty_LogitechLCD/0x00908F6F_FUN_00908F6F.cpp
// FUNCTION: 0x00908F6F
int FUN_00908F6F()
{
    if (DAT_00C3FAD4)
        return 0x4df;
    if (FUN_00908ED7())
    {
        DAT_00C3FAD4 = 1;
        _ReadWriteBarrier();
        int (*f)() = *reinterpret_cast<int (*volatile *)()>(DAT_00C4DAE4);
        return f();
    }
    return 0x6ba;
}

extern int FUN_00908EB5();
struct LcdTable
{
    void *slot0;
    unsigned long(__stdcall *deInit)();
};
#pragma optimize("s", on)
// Shuts the LCD interface down when initialized: calls the library's slot 1,
// unloads it and clears the initialized flag.
// FUNCTION: 0x00908F9E
unsigned long __stdcall lgLcdDeInit()
{
    if (!DAT_00C3FAD4)
        return 0;
    unsigned long result = ((LcdTable *)DAT_00C4DAE4)->deInit();
    FUN_00908EB5();
    DAT_00C3FAD4 = 0;
    return result;
}
