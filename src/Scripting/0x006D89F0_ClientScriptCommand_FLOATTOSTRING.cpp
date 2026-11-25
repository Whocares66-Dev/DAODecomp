#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)



// FUNCTION: 0x006D89F0
int ClientScriptCommand::FLOATTOSTRING(int commandId, int argumentCount)
{
    float value = 0.0f;
    ECBase::ECString fmt;
    ECBase::ECString out;
    int width;
    int precision;
    if (g_VirtualMachine->StackPopFloat(&value) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&width) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&precision) == 0)
        return -0x27f;
    if (width <= 18) {
        if (width < 0) width = 0;
    } else {
        width = 18;
    }
    if (precision <= 9) {
        if (precision < 0) precision = 0;
    } else {
        precision = 9;
    }
    if (width >= 10)
        ECBase::ECString::Format(&fmt, L"%%%2d.%02df", width, precision);
    else
        ECBase::ECString::Format(&fmt, L"%%%1d.%02df", width, precision);
    const wchar_t* format = fmt.c_str();
    ECBase::ECString::Format(&out, (unsigned short*)format, value);
    if (g_VirtualMachine->StackPushString(&out) == 0)
        return -0x27e;
    return 0;
}
