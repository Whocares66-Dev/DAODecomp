#include "SmartData/Attribute.h"
#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D9330
int ClientScriptCommand::GETITEMMATERIALTYPE(int commandId, int argumentCount)
{
    int obj = 0xffffffff;
    int value = 0;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    void* item = g_clientExoApp->GetItemById(obj);
    if (item != 0)
        value = ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)item + 0x4fc))->Get();
    int r = g_VirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : -0x27e;
}
