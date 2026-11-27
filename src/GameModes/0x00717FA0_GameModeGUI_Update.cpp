// Candidate for 0x00717FA0 GameModeGUI::Update.

#include "LodManager.h"
#include "GUI/GUICharacterRecord.h"
#include "CClientExoApp.h"
#include "GameMode.h"
#include "GameModeGUI.h"
#include "CCParty.h"
#include "GUI/GUICharGen.h"


extern LodManager g_lodManager;



class GUISystem {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void* GetScene(int id);
};

extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x00717FA0
void GameModeGUI::Update(float dt)
{
    if (ShouldUpdateLod()) {
        g_lodManager.Update(dt);
    }
    UpdateInputContext();
    UpdateCursorShape(dt);
    GUISystem* gui = (GUISystem *)(g_clientExoApp->guiSystem);
    if (gui != 0) {
        GUI::GUICharacterRecord* a = (GUI::GUICharacterRecord*)gui->GetScene(8);
        if (a != 0 && a->shown) {
            a->UpdatePaperdoll(dt);
        }
        GUI::GUICharGen* b = (GUI::GUICharGen*)gui->GetScene(1);
        if (b != 0 && b->shown) {
            b->UpdatePaperdoll(dt);
        }
        GUI::GUICharacterRecord* c = (GUI::GUICharacterRecord*)gui->GetScene(0);
        if (c != 0 && c->shown) {
            c->UpdatePaperdoll(dt);
        }
    }
    if (g_clientExoApp->GetParty() != 0) {
        g_clientExoApp->GetParty()->UpdateMemberGuiStats();
    }
    ProcessGUIRequest();
}
