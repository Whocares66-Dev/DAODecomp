#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class PartyTactics {
public:
    static void* EntryOf(int id, int index);
};



// FUNCTION: 0x0066AFC0
int ScriptCommand::GETTACTICCOMMAND(int, int)
{
    int value = 0;
    int obj;
    int idx;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    idx = idx - 1;
    void* entry = PartyTactics::EntryOf(obj, idx);
    if (entry != 0)
        value = ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)entry + 0xa8))->Get();
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}
