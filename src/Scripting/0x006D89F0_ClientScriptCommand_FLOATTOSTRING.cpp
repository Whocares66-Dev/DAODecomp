#include <windows.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

#pragma strict_gs_check(on)

class CVirtualMachine {
public:
    int StackPopFloat(float* value);
    int StackPopInteger(int* value);
    int StackPushString(std::wstring* s);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void vslot28();
    virtual void vslot2C();
    virtual void vslot30();
    virtual void vslot34();
    virtual void vslot38();
    virtual void unk3C(int value);
    int FLOATTOSTRING(int commandId, int argumentCount);
private:
    int unk04[4];
    int unk14;
};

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
        ECBase::ECString::Format(&fmt, (unsigned short*)L"%%%2d.%02df", width, precision);
    else
        ECBase::ECString::Format(&fmt, (unsigned short*)L"%%%1d.%02df", width, precision);
    const wchar_t* format = fmt.heap;
    if (fmt._Myres < 8) format = fmt.buffer;
    ECBase::ECString::Format(&out, (unsigned short*)format, value);
    if (g_VirtualMachine->StackPushString(&out) == 0)
        return -0x27e;
    return 0;
}
