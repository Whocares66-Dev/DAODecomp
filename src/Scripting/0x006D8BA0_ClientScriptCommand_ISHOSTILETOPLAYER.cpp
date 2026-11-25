#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

#include "Stub.h"

class CClientExoApp {
public:
    void* GetCreatureById(void* id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D8BA0
int ClientScriptCommand::ISHOSTILETOPLAYER(int commandId, int argumentCount)
{
    int value = 0;
    void* obj;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return -0x27f;
    void* creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0) {
        Stub* s = (Stub*)((char*)creature + 0x4e8);
        value = s->GetByte_0xC();
    }
    int r = g_VirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : -0x27e;
}
