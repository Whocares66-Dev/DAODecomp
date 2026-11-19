#include <windows.h>

class EngineStruct {
public:
    virtual void vslot00(int flag);
    int unk04[7];
    int unk20;
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int type, EngineStruct** out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int GETEFFECTID(int commandId, int argumentCount);
};

// FUNCTION: 0x006D7980
int ClientScriptCommand::GETEFFECTID(int commandId, int argumentCount)
{
    EngineStruct* obj;
    if (g_VirtualMachine->StackPopEngineStructure(3, &obj) == 0)
        return -0x27f;
    int v = -1;
    if (obj != 0)
        v = obj->unk20;
    if (g_VirtualMachine->StackPushInteger(v) == 0)
        return -0x27e;
    if (obj != 0)
        obj->vslot00(1);
    return 0;
}
