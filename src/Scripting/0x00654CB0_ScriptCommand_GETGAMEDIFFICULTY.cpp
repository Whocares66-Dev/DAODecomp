#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CClientOptions {
public:
    char pad0[0x68];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr68;
};
extern CClientOptions* g_ClientOptions;



// FUNCTION: 0x00654CB0
int ScriptCommand::GETGAMEDIFFICULTY(int, int)
{
    int v = g_ClientOptions->attr68.Get();
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : -638;
}
