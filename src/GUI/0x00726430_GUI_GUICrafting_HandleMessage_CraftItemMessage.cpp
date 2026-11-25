#include "SmartData/Attribute.h"
#include "CScriptEvent.h"
#include <windows.h>
#include "CountIngredientsMessage.h"  // verified class header (tools/adopt.py)
// Both verified headers carry their own message base declarations.
#include "CraftItemMessage.h"  // verified class header (tools/adopt.py)

namespace Messages {

}



class Inventory {
public:
    void CraftRecipe(int recipe);
};

class CCParty {
public:
    char pad0[0x20c];
    Inventory* inventory;
};



class CCModule {
public:
    virtual void vf0();
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x4;
    int GetId() { return field_0x4.Get(); }
};

class AIMaster {
public:
    void DeliverNow(int a, int b, int c, void* d);
};





class CClientExoApp {
public:
    CCParty* GetParty();
    CCModule* GetModule();
    char pad0[0x1ac];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
class GUICrafting {
public:
    bool HandleMessage_CraftItemMessage(CraftItemMessage* msg);
    void HandleMessage_CountIngredientsMessage(const CountIngredientsMessage& msg);
};
}

// FUNCTION: 0x00726430
bool GUI::GUICrafting::HandleMessage_CraftItemMessage(CraftItemMessage* msg)
{
    CCParty* party = g_clientExoApp->GetParty();
    if (party->inventory != 0) {
        party->inventory->CraftRecipe(msg->recipeId);
        {
        CScriptEvent* ev = new CScriptEvent;
        ev->type = 0x66;
        ev->SetObject(0, msg->objectId);
        int attr = -1;
        if (g_clientExoApp->GetModule() != 0) {
            attr = g_clientExoApp->GetModule()->GetId();
        }
        ev->creator = attr;
        AIMaster* ai = g_clientExoApp->aiMaster;
        ai->DeliverNow(attr, attr, 10, ev);
        }
        HandleMessage_CountIngredientsMessage(CountIngredientsMessage());
        return true;
    }
    return false;
}
