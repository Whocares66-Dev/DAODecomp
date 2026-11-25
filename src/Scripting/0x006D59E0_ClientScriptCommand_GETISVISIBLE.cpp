#include "CVirtualMachine.h"
#include <windows.h>



class CClientExoApp {
public:
    void* GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    int GETISVISIBLE(int commandId, int argumentCount);
};

// FUNCTION: 0x006D59E0
int ClientScriptCommand::GETISVISIBLE(int commandId, int argumentCount)
{
    void* obj;
    int visible = 0;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return -0x27f;
    void* o = g_clientExoApp->GetObjectById((unsigned int)obj);
    if (o != 0)
        visible = *(unsigned char*)((char*)o + 0x23c);
    int r = g_VirtualMachine->StackPushInteger(visible);
    return r != 0 ? 0 : -0x27e;
}
