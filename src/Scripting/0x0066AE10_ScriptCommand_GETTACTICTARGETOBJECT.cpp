#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class PartyTactics {
public:
    static void* EntryOf(int id, int index);
};



// FUNCTION: 0x0066AE10
int ScriptCommand::GETTACTICTARGETOBJECT(int, int)
{
    int obj;
    int idx;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    idx = idx - 1;
    void* entry = PartyTactics::EntryOf(obj, idx);
    if (entry != 0) {
        value = (int)((SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)entry + 0x78))->Get();
    }
    return g_pVirtualMachine->StackPushObject(value) != 0 ? 0 : -638;
}
