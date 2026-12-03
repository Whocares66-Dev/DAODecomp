struct LCDAddress
{
    int unk0;
    int unk4;
};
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
    virtual LCDAddress *GetAddress_0x4();
    int FUN_00897E00();
};
// Returns the second word of the address supplied by the virtual method.
// From src/ThirdParty_LogitechLCD/0x00897E00_FUN_00897E00.cpp
// FUNCTION: 0x00897E00
int CLCDBase::FUN_00897E00()
{
    return GetAddress_0x4()->unk4;
}

#include <exception>
#include <xstring>
#define explicit explicit __declspec(noinline)
#include <stdexcept>
#undef explicit
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
__forceinline const std::string &ready(const std::string &s)
{
    _ReadWriteBarrier();
    return s;
}
#undef _THROW
#define _THROW(x, y) throw x(ready(y))
#include <list>
// Checks and increases a list's element count.
// From src/ThirdParty_LogitechLCD/0x00899D30_FUN_00899D30.cpp
// FUNCTION: 0x00899D30 std::list<int>::_Incsize
template class std::list<int>;

// Candidate for 0x0089AFF0 FUN_0089AFF0. Check: python tools/daocheck.py <this
// file> Put the declarations it needs above (classes, callees, globals), then
// the function.

class CLCDText
{
  public:
    int pad0[14];
    int unk38;
    int pad3c[4];
    unsigned int unk4c;
    int vfunction34();
};

// From src/ThirdParty_LogitechLCD/0x0089AFF0_FUN_0089AFF0.cpp
// FUNCTION: 0x0089AFF0
int CLCDText::vfunction34()
{
    if (unk4c >= 8)
        return unk38;
    return (int)&unk38;
}
