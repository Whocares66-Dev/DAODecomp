#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>





class ScriptCommand {
public:
    int FLOATTOSTRING(int, int);
};

// FUNCTION: 0x00669100
int ScriptCommand::FLOATTOSTRING(int, int)
{
    ECBase::ECString fmt;
    ECBase::ECString out;
    float f;
    int width;
    int prec;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&width) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&prec) == 0)
        return -639;
    if (width <= 0x12) {
        if (width < 0)
            width = 0;
    } else {
        width = 0x12;
    }
    if (prec <= 9) {
        if (prec < 0)
            prec = 0;
    } else {
        prec = 9;
    }
    if (width >= 10)
        ECBase::ECString::Format(&fmt, L"%%%2d.%02df", width, prec);
    else
        ECBase::ECString::Format(&fmt, L"%%%1d.%02df", width, prec);
    ECBase::ECString::Format(&out, fmt.c_str(), (double)f);
    if (g_pVirtualMachine->StackPushString(&out) == 0)
        return -638;
    return 0;
}
