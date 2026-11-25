#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class Core {
public:
    template<class T> bool VectorContains(T* value);
};



// FUNCTION: 0x006DA0D0
int ClientScriptCommand::INTRIGGER(int commandId, int argumentCount)
{
    int creatureId;
    int value;
    if (g_VirtualMachine->StackPopObject(&creatureId) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopObject(&value) == 0)
        return -0x27f;
    int flag = 0;
    Core* list = 0;
    int creature = g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0) {
        list = (Core*)(creature + 0xba8);
        if (list != 0)
            flag = list->VectorContains(&value);
    }
    int r = g_VirtualMachine->StackPushInteger(flag);
    return r != 0 ? 0 : -0x27e;
}
