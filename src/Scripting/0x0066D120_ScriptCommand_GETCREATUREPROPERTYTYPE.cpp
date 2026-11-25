#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>





class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CreatureProperties {
public:
    int ForScript_GetCreaturePropertyType(int prop);
};



// FUNCTION: 0x0066D120
int ScriptCommand::GETCREATUREPROPERTYTYPE(int, int)
{
    int id;
    int prop;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&prop) == 0)
        return -639;
    int value;
    char* creature = (char*)g_clientExoApp->GetCreatureById(id);
    value = 0;
    if (creature != 0) {
        SmartData::Attribute<char*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* a = (SmartData::Attribute<char*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(creature + 0x7c4);
        if (a->Get() != 0) {
            char* p = ((SmartData::Attribute<char*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(creature + 0x7c4))->Get();
            value = ((CreatureProperties*)(p + 0x190))->ForScript_GetCreaturePropertyType(prop);
        }
    }
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}
