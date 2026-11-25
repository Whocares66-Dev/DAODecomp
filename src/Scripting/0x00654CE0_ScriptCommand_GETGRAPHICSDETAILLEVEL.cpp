#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CClientOptions {
public:
    int pad0[0x4F0 / 4];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_4F0;
};



extern CClientOptions* g_ClientOptions;



// FUNCTION: 0x00654CE0
int ScriptCommand::GETGRAPHICSDETAILLEVEL(int, int)
{
    int v = g_ClientOptions->field_4F0.Get();
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : -638;
}
