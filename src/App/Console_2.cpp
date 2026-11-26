#include "ECBase/ECString.h"
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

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

namespace Math {

class Vector4f {
public:
    static void* __cdecl Scaled_cdecl(void* out, float scalar, void* vec);
};
}

namespace Console {
class ConsoleString {
public:
    virtual ~ConsoleString();
    virtual bool Update(float dt);
    virtual void vf08();
    virtual void* GetColor();
    virtual void vf10();
    virtual void vf14();
    virtual void SetText(void* text);
    static int s_visibleColor[4];
    static int s_fadedColor[4];
    int pad0[5];
    int unk18;
    int unk1C;
    float unk20;
    float unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    void UpdateColor();
};
}

struct V4Local {
    int x, y, z, w;
};

namespace ECBase {

}

namespace Console {
class TemplateConsoleFunc {
public:
    static ECBase::ECString s_result;
    static void* ExecuteNoArguments();
};
}

// From src/App/0x00840B50_Console_Console_EchoInput.cpp
// FUNCTION: 0x00840B50
void Console::Console::EchoInput()
{
    if (unkEC != 0) {
        ECBase::ECString line(L">");
        line = line + unkF8;
        vfunction12(&line, 0, 0, s_lineDuration);
    }
}

// From src/App/0x00844AA0_Console_ConsoleString_UpdateColor.cpp
// FUNCTION: 0x00844AA0
void Console::ConsoleString::UpdateColor()
{
    if (unk20 >= 5.0f) {
        unk28 = s_visibleColor[0];
        unk2C = s_visibleColor[1];
        unk30 = s_visibleColor[2];
        unk34 = s_visibleColor[3];
        return;
    }
    float t = unk20 / unk24;
    if (t < 0.0f) {
        unk28 = s_fadedColor[0];
        unk2C = s_fadedColor[1];
        unk30 = s_fadedColor[2];
        unk34 = s_fadedColor[3];
        return;
    }
    if (t >= 1.0f) {
        t = 1.0f;
    }
    V4Local local30;
    V4Local local20;
    V4Local local10;
    int* r = (int*)((Math::VectorUA4f*)Math::Vector4f::Scaled_cdecl(&local10, t, s_visibleColor))->Add(&local20, Math::Vector4f::Scaled_cdecl(&local30, 1.0f - t, s_fadedColor));
    unk28 = r[0];
    unk2C = r[1];
    unk30 = r[2];
    unk34 = r[3];
}

// From src/App/0x00844BF0_Console_TemplateConsoleFunc_ExecuteNoArguments.cpp
// FUNCTION: 0x00844BF0
void* Console::TemplateConsoleFunc::ExecuteNoArguments()
{
    s_result.Assign(L"");
    return &s_result;
}
