#include "CVirtualMachine.h"
#include <windows.h>



class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

#include "Stub.h"
extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    int GETCOMMANDQUEUESIZE(int commandId, int argumentCount);
};

// FUNCTION: 0x006D9F90
int ClientScriptCommand::GETCOMMANDQUEUESIZE(int commandId, int argumentCount)
{
    unsigned int value = 0;
    void* obj;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return -0x27f;
    int target = g_clientExoApp->GetObjectById((unsigned int)obj);
    if (target != 0) {
        Stub* s = (Stub*)(target + 0x2cc);
        value = s->GetDword_0x8();
    }
    int r = g_VirtualMachine->StackPushInteger((int)value);
    return r != 0 ? 0 : -0x27e;
}
