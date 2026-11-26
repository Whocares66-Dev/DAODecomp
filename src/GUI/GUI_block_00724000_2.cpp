#include "CClientExoApp.h"
#include "ContentManager.h"
#include "EclipseGame.h"
#include "GUI/GUIScene.h"
#include "GUI/Ingredient.h"
#include "SmartData/Attribute.h"
#include "CScriptEvent.h"
#include <windows.h>
#include "CountIngredientsMessage.h"  // verified class header (tools/adopt.py)
#include "CraftItemMessage.h"  // verified class header (tools/adopt.py)
#include "CCParty.h"
#include "AIMaster.h"
#include "Inventory.h"

struct GUISystemStandIn {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void SetPriority(int p);
};


extern CClientExoApp* g_clientExoApp;


class OnlineFeatures {
public:
    char pad0[0x6d20];
    ContentManager* contentManager;
};



namespace GUI {


class GUIPurchaseConfirm : public GUIScene {
public:
    bool HandleMessage_ConfirmPurchaseMessage(void* message);
};
}

// Both verified headers carry their own message base declarations.







class CCModule {
public:
    virtual void vf0();
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x4;
    int GetId() { return field_0x4.Get(); }
};









extern CClientExoApp* g_clientExoApp;

namespace GUI {
class GUICrafting {
public:
    bool HandleMessage_CraftItemMessage(CraftItemMessage* msg);
    void HandleMessage_CountIngredientsMessage(const CountIngredientsMessage& msg);
};
}

// From src/GUI/0x00724A50_GUI_GUIPurchaseConfirm_HandleMessage_ConfirmPurchaseMessage.cpp
// FUNCTION: 0x00724A50
bool GUI::GUIPurchaseConfirm::HandleMessage_ConfirmPurchaseMessage(void* message)
{
    bool result = false;
    if (EclipseGame::Get() != 0) {
        OnlineFeatures* of = EclipseGame::Get()->GetOnlineFeatures();
        if (of->contentManager != 0) {
            result = of->contentManager->ConfirmPurchase();
        }
    }
    if (g_clientExoApp != 0) {
        GUISystemStandIn* sys = (GUISystemStandIn *)(g_clientExoApp->guiSystem);
        if (sys != 0) {
            sys->SetPriority(0x32);
        }
    }
    return result;
}

// From src/GUI/0x00726200_GUI_Ingredient_Ingredient.cpp
// FUNCTION: 0x00726200 GUI::Ingredient::~Ingredient
void EmitIngredientDestructor(GUI::Ingredient* object)
{
    object->GUI::Ingredient::~Ingredient();
}

// From src/GUI/0x00726430_GUI_GUICrafting_HandleMessage_CraftItemMessage.cpp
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
