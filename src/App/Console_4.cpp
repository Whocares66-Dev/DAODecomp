#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

class ConsoleSub {
public:
    virtual void unkVf0();
    virtual void unkVf1();
    virtual void unkVf2();
    virtual void unkVf3();
    virtual void unkVf4();
    virtual void unkVf5();
    virtual void SetViewportHeight(int height);
};

namespace Console {
class Console {
public:
    int pad0[0x78 / 4];
    ConsoleSub* unk78;
    void SetViewportHeight(int height);
};
}

namespace ECBase {

}

namespace Console {
class TemplateConsoleFunc {
public:
    TemplateConsoleFunc(void* name, void* function, bool flag);
    static ECBase::ECString s_result;
    static void* ExecuteNoArguments();
    static void* Create(void* name, void* function);
    int pad0[10];
};
}

// From src/App/0x00840D60_Console_Console_SetViewportHeight.cpp
// FUNCTION: 0x00840D60
void Console::Console::SetViewportHeight(int height)
{
    unk78->SetViewportHeight(height);
}

// From src/App/0x00844D10_Console_TemplateConsoleFunc_Create.cpp
// FUNCTION: 0x00844D10
void* Console::TemplateConsoleFunc::Create(void* name, void* function)
{
    return new TemplateConsoleFunc(name, function, false);
}
