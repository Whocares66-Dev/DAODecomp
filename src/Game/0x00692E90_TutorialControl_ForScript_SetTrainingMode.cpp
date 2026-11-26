#include "TutorialControl.h"
#include "CClientOptions.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CScriptEvent.h"
#include "SaveLoadProxy.h"
#include "GameMode.h"
#include "GameModeController.h"
#include "GUI/DragonAgeGUISystem.h"
#include "InputModes.h"

extern CClientOptions* g_ClientOptions;

static __forceinline void PushInputMode(const ECBase::ECString& name)
{
    InputModes::Get()->Push(&name);
}

static __forceinline void DeliverEvent(CCObject* creature, CScriptEvent*& ev, const ECBase::ECString& script)
{
    creature->DeliverEventScript(ev, const_cast<ECBase::ECString*>(&script));
}

static __forceinline void MarkAsSeen(CClientOptions* opt, int mode)
{
    unsigned bit = 1u << (mode - 1);
    int marked = opt->attr1C8.Get() | bit;
    opt->attr1C8.Set(marked);
}

// FUNCTION: 0x00692E90
void TutorialControl::ForScript_SetTrainingMode(int mode)
{
    while (mode != 0) {
        CClientOptions* opt = g_ClientOptions;
        if (!opt->attr98.Get()) {
            mode = 0;
        } else if (mode > 32) {
            mode = 0;
            break;
        }
        unsigned bit = 1u << (mode - 1);
        if (!(bit & opt->attr1C8.Get())) break;
        mode = 0;
    }
    if (mode == i88) return;

    attr8c.Set(0);
    i9c = 0;
    ia0 = 0;
    if (i88) {
        MarkAsSeen(g_ClientOptions, i88);
        g_ClientOptions->SaveToDragonAgeIni();
        g_ClientOptions->CopyToSaved(true);
    }
    if (mode) {
        int gm = g_clientExoApp->GetGameMode();
        if (gm == 0 || gm == 1) {
            g_clientExoApp->SetPaused(true, false);
            PushInputMode(L"TrainingTutorialMode");
        }
        i88 = mode;
        CCCreature* creature = g_clientExoApp->GetControlledCreature();
        if (creature) {
            CScriptEvent* ev = new CScriptEvent;
            ev->type = 0x423;
            ev->SetInteger(0, mode);
            DeliverEvent(creature, ev, L"genev_tutorial");
        }
    } else {
        i88 = 0;
        GUI::DragonAgeGUISystem* gui = static_cast<GUI::DragonAgeGUISystem*>(g_clientExoApp->guiSystem);
        if (gui) gui->SetAllGuiHighlights(false);
        InputModes::Get()->Pop(L"TrainingTutorialMode");
        int gm = g_clientExoApp->GetGameMode();
        if (gm == 0 || gm == 1) {
            g_clientExoApp->SetPaused(false, false);
        } else if (gm == 3) {
            GameMode* m = g_clientExoApp->gameModeController->modes[3];
            if (m) *((unsigned char*)m + 0x94) = 0;
        } else if (gm == 11) {
            GameMode* m = g_clientExoApp->gameModeController->modes[11];
            if (m) *((unsigned char*)m + 0x85) = 0;
        } else if (gm == 12) {
            GUI::GUIScene* window = g_clientExoApp->guiSystem->Scene(0x1b);
            if (window) *((unsigned char*)window + 0xc0) = 0;
        }
    }
    g_clientExoApp->saveLoadProxy->PublishSavingEnabled();
    g_clientExoApp->guiSystem->OnGameModeChanged();
}
