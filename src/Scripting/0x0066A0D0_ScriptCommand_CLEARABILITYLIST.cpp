#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCCreatureStats {
public:
    void ForScript_CharGen_ClearAbilityList(unsigned int param);
};





// FUNCTION: 0x0066A0D0
int ScriptCommand::CLEARABILITYLIST(int, int b)
{
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int n = 0;
    if (b > 1 && g_pVirtualMachine->StackPopInteger(&n) == 0)
        return -639;
    int c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0) {
        SmartData::Attribute<::CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* a = (SmartData::Attribute<::CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)c + 0x7c4);
        a->Get()->ForScript_CharGen_ClearAbilityList(n);
    }
    return 0;
}
