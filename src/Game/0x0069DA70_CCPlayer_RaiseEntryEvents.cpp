#include "SmartData/Attribute.h"
#include "CScriptEvent.h"
// Candidate for 0x0069DA70 CCPlayer::RaiseEntryEvents.



class CCModule {
public:
    int pad0;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;
    int IsEventEnabled(unsigned int eventType);
};

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;



class CCObject {
public:
    int pad0;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;
    int ForScript_IsDead();
    int IsEventEnabled(unsigned int key);
};

class CCreature;

class CCPlayer {
public:
    char pad0[0x60];
    int playerId;
    CCreature* GetControlledCreature();
    void RaiseEntryEvents(void* creature);
};

// FUNCTION: 0x0069DA70
void CCPlayer::RaiseEntryEvents(void* creature)
{
    CCModule* module = g_clientExoApp->GetModule();
    CScriptEvent* ev = 0;
    if (module != 0) {
        if (module->IsEventEnabled(8) == 1) {
            ev = new CScriptEvent();
            ev->type = 8;
            ev->creator = ((CCObject*)creature)->attr4.Get();
            int a = module->attr4.Get();
            int pid = playerId;
            AIMaster* am = g_clientExoApp->aiMaster;
            am->AddEventDeltaTime(0, 0, pid, a, 10, (int)ev);
        }
        CCObject* obj = (CCObject*)creature;
        if (obj->ForScript_IsDead() == 1) {
            if (obj->IsEventEnabled(4) == 1) {
                CScriptEvent* ev2 = new CScriptEvent();
                ev2->type = 4;
                CCreature* c = GetControlledCreature();
                g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, -1,
                    ((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)c + 4))->Get(), 10, (int)ev2);
            }
        }
    }
}
