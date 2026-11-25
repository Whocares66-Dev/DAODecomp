#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class PartyTactics {
public:
    static void* __cdecl EntryOf(int id, int index);
};



// FUNCTION: 0x0066AF30
int ScriptCommand::GETTACTICCONDITIONOBJECT(int, int)
{
    int value = -1;
    int obj;
    int idx;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    idx = idx - 1;
    void* entry = PartyTactics::EntryOf(obj, idx);
    if (entry != 0) {
        SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* attr = (SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)entry + 0x98);
        value = (int)attr->Get();
    }
    if (g_pVirtualMachine->StackPushObject(value) != 0)
        return 0;
    return -638;
}
