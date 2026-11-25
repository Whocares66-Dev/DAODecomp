#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class PartyTactics {
public:
    static void* EntryOf(void* id, int index);
};



// FUNCTION: 0x0066B050
int ScriptCommand::GETTACTICCOMMANDPARAM(int, int)
{
    int value = 0;
    void* obj;
    int index;
    if (g_pVirtualMachine->StackPopObject((int *)&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return -639;
    index = index - 1;
    void* entry = PartyTactics::EntryOf(obj, index);
    if (entry != 0) {
        SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* attr = (SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)entry + 0xb8);
        value = attr->Get();
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}
