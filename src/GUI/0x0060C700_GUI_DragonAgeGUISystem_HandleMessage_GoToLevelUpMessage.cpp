#include "SmartData/Attribute.h"
class CCModule;
class CCParty;
class CCCreature;
class CDataArrays;
class CScriptEvent;
class AIMaster;
class CClientExoApp;



#include "Stub.h"

class CCModule {
public:
    char pad0[4];
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
};

class CCCreature {
public:
    char pad0[0xb84];
    Stub gate;
    bool CanLevelUp();
};

class CDataArrays {
public:
    char pad0[0x20];
    int unk20;
    void* unk24;
    void SetObject(int a, unsigned int b);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    char pad1[0x28];
};

class AIMaster {
public:
    void DeliverNow(void* a, void* b, int c, CDataArrays* d);
};

class CClientExoApp {
public:
    CCParty* GetParty();
    int GetControlledCreatureId();
    int GetCreatureById(unsigned int id);
    CCModule* GetModule();
    char pad0[0x1ac];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

struct GoToLevelUpMessage {
    int unk0;
    unsigned int creatureId;
    bool flag;
};

namespace GUI {
class DragonAgeGUISystem {
public:
    bool HandleMessage_GoToLevelUpMessage(void* message);
};
}

// FUNCTION: 0x0060C700
bool GUI::DragonAgeGUISystem::HandleMessage_GoToLevelUpMessage(void* message)
{
    GoToLevelUpMessage* msg = (GoToLevelUpMessage*)message;
    g_clientExoApp->GetParty();
    unsigned int id;
    if (g_clientExoApp == 0) {
        id = 0xffffffff;
    } else {
        id = g_clientExoApp->GetControlledCreatureId();
    }
    CCCreature* a = (CCCreature*)g_clientExoApp->GetCreatureById(id);
    CCCreature* b = (CCCreature*)g_clientExoApp->GetCreatureById(msg->creatureId);
    unsigned int target = 0xffffffff;
    if (a != 0 && a->gate.GetByte_0xC() && msg->flag) {
        target = id;
    } else if (b != 0 && b->CanLevelUp()) {
        target = msg->creatureId;
    }
    if (target != 0xffffffff) {
        CCModule* mod = g_clientExoApp->GetModule();
        void* pv = mod->attr.Get();
        CScriptEvent* ev = new CScriptEvent();
        ev->unk24 = pv;
        ev->unk20 = 0x18;
        ev->SetObject(0, target);
        g_clientExoApp->aiMaster->DeliverNow(pv, pv, 10, ev);
    }
    return true;
}
