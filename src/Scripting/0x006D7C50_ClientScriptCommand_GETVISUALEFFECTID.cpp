#include <windows.h>

class CDataArrays {
public:
    char pad0[0x24];
    int kind;
    int GetInteger(unsigned int index);
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int type, CDataArrays** out);
    int StackPushInteger(int value);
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
    int GETVISUALEFFECTID(int commandId, int argumentCount);
};

// FUNCTION: 0x006D7C50
int ClientScriptCommand::GETVISUALEFFECTID(int commandId, int argumentCount)
{
    CDataArrays* arr = 0;
    int val = 0;
    if (g_VirtualMachine->StackPopEngineStructure(3, &arr) == 0)
        return -0x27f;
    if (arr != 0 && arr->kind == 4)
        val = arr->GetInteger(0);
    int r = g_VirtualMachine->StackPushInteger(val);
    return r != 0 ? 0 : -0x27e;
}
