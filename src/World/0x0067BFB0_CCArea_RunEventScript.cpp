#include "SmartData/Attribute.h"
class CScriptEvent {
public:
    virtual void vf00(int flag);
    int pad0[7];
    int unk20;
};

class SpellRimSlots {
public:
    static void OnScriptEvent(void* event);
};

class CVirtualMachine {
public:
    void RunScript(void* script, int a, int b, int c);
};

extern CVirtualMachine* g_pVirtualMachine;

class CCArea {
public:
    char pad0[4];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attribute;
    char pad1[0x3c4 - 4 - sizeof(SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>)];
    CScriptEvent* currentEvent;
    void RunEventScript(CScriptEvent* event, void* script);
};

// FUNCTION: 0x0067BFB0
void CCArea::RunEventScript(CScriptEvent* event, void* script)
{
    CScriptEvent* prev = currentEvent;
    currentEvent = event;
    g_pVirtualMachine->RunScript(script, attribute.Get(), 1, event->unk20);
    SpellRimSlots::OnScriptEvent(event);
    event->vf00(1);
    currentEvent = prev;
}
