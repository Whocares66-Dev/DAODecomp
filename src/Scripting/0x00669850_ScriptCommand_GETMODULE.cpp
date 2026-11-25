#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CCModule {
public:
    int unk0;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
};

class CClientExoApp {
public:
    CCModule* GetModule();
};



extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x00669850
int ScriptCommand::GETMODULE(int, int)
{
    int value = -1;
    CCModule* m = g_clientExoApp->GetModule();
    if (m != 0)
        value = m->attr.Get();
    int r = g_pVirtualMachine->StackPushObject(value);
    return (r != 0) ? 0 : -638;
}
