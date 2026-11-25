#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CClientOptions {
public:
    int pad0[0x2A];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
};



extern CClientOptions* g_ClientOptions;



// FUNCTION: 0x00666B10
int ScriptCommand::GETGAMEPLOTASSIST(int, int)
{
    int v = g_ClientOptions->attr.Get();
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : -638;
}
