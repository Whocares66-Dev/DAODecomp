#include "SmartData/Attribute.h"
// Candidate for 0x0076E400 GameModeDead::HandleMessage_DeathResurrectPartyMessage.



class CDataArrays {
public:
    int data[8];
    void SetObject(int index, void* obj);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int unk20;
    void* unk24;
    char pad[0x50 - 0x28];
};

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CCModule {
public:
    char pad0[4];
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field4;
};

class CClientExoApp {
public:
    CCModule* GetModule();
    char pad0[0x1ac];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;
void* GetControlledCreature();

class GameModeDead {
public:
    static bool __stdcall HandleMessage_DeathResurrectPartyMessage(void* message);
};

// FUNCTION: 0x0076E400
bool __stdcall GameModeDead::HandleMessage_DeathResurrectPartyMessage(void* message)
{
    CCModule* module = g_clientExoApp->GetModule();
    void* attr = module->field4.Get();
    char* creature = (char*)GetControlledCreature();
    if (creature != 0) {
        CScriptEvent* ev = new CScriptEvent();
        ev->unk24 = attr;
        void* value = ((SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(creature + 4))->Get();
        ev->SetObject(0, value);
        ev->unk20 = 0x3d;
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, (int)attr, (int)attr, 10, (int)ev);
    }
    return true;
}
