#include "ECBase/ECString.h"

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

// From src/App/0x00844D10_Console_TemplateConsoleFunc_Create.cpp
// FUNCTION: 0x00844D10
void* Console::TemplateConsoleFunc::Create(void* name, void* function)
{
    return new TemplateConsoleFunc(name, function, false);
}
