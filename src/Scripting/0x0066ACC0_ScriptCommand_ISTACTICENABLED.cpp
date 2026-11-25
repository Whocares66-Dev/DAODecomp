#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



#include "Stub.h"

class PartyTacticsEntry {
public:
    char pad0[0x58];
};

class PartyTactics {
public:
    static PartyTacticsEntry* EntryOf(int id, int index);
};



// FUNCTION: 0x0066ACC0
int ScriptCommand::ISTACTICENABLED(int, int)
{
    int value = 0;
    int obj;
    int idx;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    idx = idx - 1;
    PartyTacticsEntry* e = PartyTactics::EntryOf(obj, idx);
    if (e != 0) {
        value = ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)e + 0xa8))->Get() != 0;
        value &= ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)e + 0x88))->Get() != 0;
        value &= ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)e + 0x68))->Get() != 0;
        value &= ((Stub*)((char*)e + 0x58))->GetByte_0xC();
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}
