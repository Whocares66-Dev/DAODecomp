#include "SmartData/Attribute.h"
class CScriptEvent {
public:
    virtual void Fire(int flag);
    char pad4[0x20 - 4];
    int id20;
};

class CVirtualMachine {
public:
    int RunScript(void* script, int a, int b, int c);
};

extern CVirtualMachine* g_pVirtualMachine;

class CCModule {
public:
    char pad0[4];
    char pad4[0x390 - 4];
    CScriptEvent* currentEvent;
    void RunEventScript(CScriptEvent* ev, void* script, bool fire);
};

// FUNCTION: 0x005FE840
void CCModule::RunEventScript(CScriptEvent* ev, void* script, bool fire)
{
    CScriptEvent* prev = currentEvent;
    currentEvent = ev;
    g_pVirtualMachine->RunScript(script, ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)this + 4))->Get(), 1, ev->id20);
    if (fire) {
        ev->Fire(1);
    }
    currentEvent = prev;
}
