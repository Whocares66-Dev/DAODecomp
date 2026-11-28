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

class CLCDStreamingText
{
  public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void ResetUpdate();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual int v5c();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7c();
    virtual void v80(const wchar_t *);
    void SetText(const wchar_t *);
};
class CEzLcdPage
{
  public:
    CLCDStreamingText *GetObjectW(int);
    int FUN_008983D0(int, const wchar_t *, int);
};
// Sets the text of a page object when its type supports text.
// From src/ThirdParty_LogitechLCD/0x008983D0_FUN_008983D0.cpp
// FUNCTION: 0x008983D0
int CEzLcdPage::FUN_008983D0(int id, const wchar_t *text, int reset)
{
    CLCDStreamingText *obj = GetObjectW(id);
    if (obj && (obj->v5c() == 1 || obj->v5c() == 0))
    {
        if (obj->v5c() == 1)
        {
            obj->v80(text);
            return 0;
        }
        if (obj->v5c() == 0)
        {
            obj->SetText(text);
            if (reset)
                obj->ResetUpdate();
            return 0;
        }
    }
    return 0x80004005;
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
