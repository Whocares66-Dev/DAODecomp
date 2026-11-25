#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D7F90
int ClientScriptCommand::GETBASEITEMTYPE(int commandId, int argumentCount)
{
    int itemId = 0xffffffff;
    unsigned int value = 0;
    if (g_VirtualMachine->StackPopObject(&itemId) == 0)
        return -0x27f;
    void* item = g_clientExoApp->GetItemById(itemId);
    if (item != 0)
        value = *(unsigned short*)((char*)item + 0x464);
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : -0x27e;
}
