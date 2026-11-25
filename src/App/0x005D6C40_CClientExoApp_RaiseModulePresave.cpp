#include "SmartData/Attribute.h"
#include "CScriptEvent.h"
// Candidate for 0x005D6C40 CClientExoApp::RaiseModulePresave.



class CCModule {
public:
    char pad0[4];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x4;
};

class CCreature {
public:
    char pad0[4];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;
};



class CCPlayer {
public:
    char pad0[0x60];
    int playerId;
    CCreature* GetControlledCreature();
};

#include "AIMaster.h"


class CClientExoApp {
public:
    char pad0[0xd0];
    CCPlayer* player;
    char pad1[0x1ac - 0xd4];
    AIMaster* aiMaster;

    CCModule* GetModule();
    void RaiseModulePresave();
};

// FUNCTION: 0x005D6C40
void CClientExoApp::RaiseModulePresave()
{
    CCreature* creature = player->GetControlledCreature();
    if (creature != 0) {
        CScriptEvent* ev = new CScriptEvent();
        ev->type = 0x3e;
        ev->creator = creature->attr4.Get();
        if (aiMaster != 0) {
            if (GetModule() != 0) {
                CCModule* m = GetModule();
                aiMaster->DeliverNow(player->playerId, m->field_0x4.Get(), 10, ev);
            }
        }
    }
}
