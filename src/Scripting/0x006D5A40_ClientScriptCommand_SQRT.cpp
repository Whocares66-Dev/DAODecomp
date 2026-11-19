#include <windows.h>
#include <math.h>

class CVirtualMachine {
public:
    int StackPopFloat(float* out);
    int StackPushFloat(float value);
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
    int SQRT(int commandId, int argumentCount);
};

// FUNCTION: 0x006D5A40
int ClientScriptCommand::SQRT(int commandId, int argumentCount)
{
    float value;
    if (g_VirtualMachine->StackPopFloat(&value) == 0)
        return -639;
    float result;
    if (value > 0.0f)
        result = (float)sqrt(value);
    else
        result = 0.0f;
    return g_VirtualMachine->StackPushFloat(result) != 0 ? 0 : -638;
}
