// Candidate for 0x007193C0 GameModeCharGen::Update.

#include "CClientExoApp.h"
#include "GameMode.h"
#include "GameModeCharGen.h"
#include "AIMaster.h"
#include "GUI/GUICharGen.h"


class GUISystem {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual GUI::GUICharGen* GetGUICharGen(int id);
};

#include "CCParty.h"



extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x007193C0
void GameModeCharGen::Update(float dt)
{
    AIMaster* ai = g_clientExoApp->aiMaster;
    ai->Update(0);
    UpdateInputContext();
    GUISystem* gs = (GUISystem *)(g_clientExoApp->guiSystem);
    if (gs != 0) {
        GUI::GUICharGen* cg = gs->GetGUICharGen(1);
        if (cg != 0 && cg->shown) {
            cg->UpdatePaperdoll(dt);
        }
    }
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        party = g_clientExoApp->GetParty();
        party->UpdateMemberGuiStats();
    }
    ProcessGUIRequest();
    GameMode::Update(dt);
}
