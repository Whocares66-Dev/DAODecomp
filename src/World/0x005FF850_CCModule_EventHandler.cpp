#include "SmartData/Attribute.h"
#include "CVirtualMachine.h"


extern CVirtualMachine* g_pVirtualMachine;

class CCModule {
public:
    char pad0[4];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
    void RunEventScripts(void* event);
    void EventHandler(int type, int a2, void** p, int a4, int a5);
};

// FUNCTION: 0x005FF850
void CCModule::EventHandler(int type, int a2, void** p, int a4, int a5)
{
    if (type == 1) {
        if (p != 0) {
            g_pVirtualMachine->RunScriptSituation(p, attr.Get(), 1);
        }
    }
    else if (p != 0) {
        RunEventScripts(p);
    }
}
