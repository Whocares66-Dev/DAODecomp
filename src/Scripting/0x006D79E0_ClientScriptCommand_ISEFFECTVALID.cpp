#include <windows.h>

class EngineStructure {
public:
    virtual void vslot00(int flag);
};

class CVirtualMachine {
public:
    int StackPushInteger(int value);
    int StackPopEngineStructure(int a, int* out);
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
    int ISEFFECTVALID(int commandId, int argumentCount);
};

// FUNCTION: 0x006D79E0
int ClientScriptCommand::ISEFFECTVALID(int commandId, int argumentCount)
{
    EngineStructure* obj = 0;
    if (g_VirtualMachine->StackPopEngineStructure(3, (int*)&obj) == 0)
        return -0x27f;
    int result = 1;
    if (obj == 0 || ((int*)obj)[9] == 0 || ((int*)obj)[0x12] == 1)
        result = 0;
    if (g_VirtualMachine->StackPushInteger(result) == 0)
        return -0x27e;
    if (obj != 0)
        obj->vslot00(1);
    return 0;
}
