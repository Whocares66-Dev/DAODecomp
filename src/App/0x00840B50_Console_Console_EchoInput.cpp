#include "ECBase/ECString.h"
namespace ECBase {

}

namespace Console {
class Console {
public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual void vfunction5();
    virtual void vfunction6();
    virtual void vfunction7();
    virtual void vfunction8();
    virtual void vfunction9();
    virtual void vfunction10();
    virtual void vfunction11();
    virtual void vfunction12(void* text, int channel, int flag, float seconds);
    int pad0[(0xEC - 4) / 4];
    unsigned char unkEC;
    unsigned char pad1[11];
    ECBase::ECString unkF8;
    static float s_lineDuration;
    void EchoInput();
};
}

// FUNCTION: 0x00840B50
void Console::Console::EchoInput()
{
    if (unkEC != 0) {
        ECBase::ECString line(L">");
        line = line + unkF8;
        vfunction12(&line, 0, 0, s_lineDuration);
    }
}
