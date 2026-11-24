#include <windows.h>
#include "ECBase/ECString.h"



namespace Console {
class Console {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual ECBase::ECString* Convert(const ECBase::ECString& s, int flag);
    static Console* Get();
};
}

class CVirtualMachine {
public:
    int StackPopString(ECBase::ECString* s);
    int StackPushString(ECBase::ECString* s);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int CONSOLECOMMAND(int commandId, int parameterCount);
};

// FUNCTION: 0x006D2830
int ClientScriptCommand::CONSOLECOMMAND(int commandId, int parameterCount)
{
    ECBase::ECString popped;
    ECBase::ECString result;
    if (g_VirtualMachine->StackPopString(&popped) == 0)
        return -0x27f;
    Console::Console* console = Console::Console::Get();
    result = *console->Convert(popped, 0);
    if (g_VirtualMachine->StackPushString(&result) == 0)
        return -0x27e;
    return 0;
}
