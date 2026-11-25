#include "CCModule.h"
#include "CCPlayer.h"
#include "CClientExoApp.h"
#include "SmartData/Attribute.h"
#include "CScriptEvent.h"
// Candidate for 0x005D6C40 CClientExoApp::RaiseModulePresave.




class CCreature {
public:
    char pad0[4];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;
};




#include "AIMaster.h"



// FUNCTION: 0x005D6C40
void CClientExoApp::RaiseModulePresave()
{
    CCreature* creature = (CCreature *)(player->GetControlledCreature());
    if (creature != 0) {
        CScriptEvent* ev = new CScriptEvent();
        ev->type = 0x3e;
        ev->creator = creature->attr4.Get();
        if (aiMaster != 0) {
            if (GetModule() != 0) {
                CCModule* m = GetModule();
                aiMaster->DeliverNow(player->playerId, m->CGameObject_data.Get(), 10, ev);
            }
        }
    }
}
