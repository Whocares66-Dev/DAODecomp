// FLAGS: /O2 /Ob1 /EHs /Oy /GS /EHsc /Gy /GF /MT /GR
#include "Multithreading/ScopedLock.h" // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"           // verified class header (tools/adopt.py)
#include <map>

extern unsigned short DAT_00AF02C0;

namespace Console
{
struct BoundCommand
{
    ECBase::ECString text;
    __declspec(noinline) ~BoundCommand();
};

class Console
{
  public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual const ECBase::ECString &vfunction4(ECBase::ECString *text, int flag);
    virtual void vfunction5();
    virtual void vfunction6();
    virtual void vfunction7();
    virtual void vfunction8();
    virtual void vfunction9();
    virtual void vfunction10();
    virtual void vfunction11();
    virtual void vfunction12(ECBase::ECString *text, int channel, int flag, float seconds);
    int pad0[(0x80 - 4) / 4];
    std::map<unsigned short, ECBase::ECString> unk80;
    unsigned char pad1[0xEC - 0x80 - sizeof(std::map<unsigned short, ECBase::ECString>)];
    unsigned char unkEC;
    unsigned char pad2[0x118 - 0xED];
    int unk118[8];
    static float s_lineDuration;
    static ECBase::ECString s_result;
    void SetOpen(unsigned char open);
    void HandleCharacter(unsigned short ch);
    ECBase::ECString *OnCharacter(unsigned short ch);
};
} // namespace Console

// FUNCTION: 0x00844420
ECBase::ECString *Console::Console::OnCharacter(unsigned short ch)
{
    Multithreading::ScopedLock lock(&unk118, false);
    lock.Lock(-1);
    if (unkEC == 0)
    {
        if (ch == DAT_00AF02C0)
        {
            SetOpen(1);
        }
        else
        {
            BoundCommand binding = {unk80[ch]};
            {
                ECBase::ECString cmd(binding.text.c_str());
                s_result = vfunction4(&cmd, 0);
            }
            {
                ECBase::ECString out(s_result.c_str());
                vfunction12(&out, 1, 0, s_lineDuration);
            }
            lock.Unlock();
            return &s_result;
        }
    }
    else
    {
        HandleCharacter(ch);
    }
    s_result.Assign(L"");
    lock.Unlock();
    return &s_result;
}

#pragma optimize("", off)
Console::BoundCommand::~BoundCommand()
{
}
#pragma optimize("", on)
