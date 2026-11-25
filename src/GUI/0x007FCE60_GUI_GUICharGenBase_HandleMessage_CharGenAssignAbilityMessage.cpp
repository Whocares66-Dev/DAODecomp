#include "SmartData/Attribute.h"
class CCModule {
public:
    char pad0[4];
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x4;
};

class AIMaster {
public:
    void DeliverNow(void* a, void* b, int c, void* d);
};

class CClientExoApp {
public:
    CCModule* GetModule();
    char pad0[0x1ac];
    AIMaster* ai;
};

class CDataArrays {
public:
    char pad0[0x20];
    void SetObject(int idx, void* obj);
    void SetInteger(int idx, int v);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int unk20;
    void* unk24;
    char pad1[0x50 - 0x28];
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
class GUICharGenBase {
public:
    bool HandleMessage_CharGenAssignAbilityMessage(int* message);
};
}

// FUNCTION: 0x007FCE60
bool GUI::GUICharGenBase::HandleMessage_CharGenAssignAbilityMessage(int* message)
{
    if (g_clientExoApp != 0 && g_clientExoApp->GetModule() != 0) {
        CCModule* pCVar1 = g_clientExoApp->GetModule();
        void* pvVar2 = pCVar1->field_0x4.Get();
        CScriptEvent* ev = new CScriptEvent();
        ev->unk24 = pvVar2;
        ev->SetObject(0, (void*)message[1]);
        ev->unk20 = 0x33;
        ev->SetInteger(0, message[2]);
        ev->SetInteger(1, message[3]);
        g_clientExoApp->ai->DeliverNow(pvVar2, pvVar2, 10, ev);
        return true;
    }
    return false;
}
