#include "SmartData/Attribute.h"
#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CClientItem;

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D9890
int ClientScriptCommand::GETITEMVALUE(int commandId, int argumentCount)
{
    int value = 0;
    void* obj;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return -0x27f;
    void* item = g_clientExoApp->GetItemById((unsigned int)obj);
    if (item != 0)
        value = ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)item + 0x5a8))->Get();
    int r = g_VirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : -0x27e;
}
