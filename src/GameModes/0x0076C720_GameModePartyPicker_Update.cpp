#include <GameModePartyPicker.h>
#include <AIMaster.h>
#include <CameraRig.h>
#include <CCArea.h>
#include <CCCreature.h>
#include <CCCreatureStats.h>
#include <CClientExoApp.h>
#include <CCModule.h>
#include <CCWayPoint.h>
#include <CScriptEvent.h>
#include <GUI/GUIFadeToBlackLoading.h>
#include <IGUISystem.h>
#include <LocString.h>
#include <LodManager.h>
#include <VfxManager.h>

extern CClientExoApp* g_clientExoApp;
extern LodManager g_lodManager;

// FUNCTION: 0x0076C720
void GameModePartyPicker::Update(float dt)
{
    static const float s_idleSeconds = 2.0f;
    GUI::GUIFadeToBlackLoading* fade = static_cast<GUI::GUIFadeToBlackLoading*>(
        g_clientExoApp->guiSystem->Scene(0x22));
    if (showing) {
        phaseTimer += dt;
        if (!fade || (fade->behaviourMask & 1) || fade->unkC0 || !(phaseTimer < s_idleSeconds)) {
            CCModule* module = g_clientExoApp->GetModule();
            unsigned id = module->CGameObject_data.Get();
            CScriptEvent* event = new CScriptEvent;
            event->creator = id;
            event->type = 0x68;
            g_clientExoApp->aiMaster->DeliverNow(id, id, 10, event);
            BuildEntries();
            SortAndPlaceEntries();
            ReadEntryRows();
            g_clientExoApp->GetModule()->overrideArea->ActivateSavingPrevious();
            SetOpeningPoses();
            SetStageCamera();
            g_clientExoApp->guiSystem->ShowScene(0x1b);
            g_clientExoApp->guiSystem->CloseScene(0x22);
            UpdateCursorShape(dt);
            showing = false;
        }
    } else if (leaving) {
        phaseTimer += dt;
        if (!fade || (fade->behaviourMask & 1) || fade->unkC0 || !(phaseTimer < s_idleSeconds)) {
            g_clientExoApp->guiSystem->CloseScene(0x1b);
            leaving = false;
            finished = true;
        }
    } else {
        StageEntry* entry = PickEntryUnderCursor();
        if (entry != hoveredEntry) {
            if (hoveredEntry) {
                hoveredEntry->RefreshTint();
                mouseOverName.GetValueAddress()->Assign(L"");
                mouseOverName.NotifyObservers();
                mouseOverDescription.GetValueAddress()->Assign(L"");
                mouseOverDescription.NotifyObservers();
            }
            hoveredEntry = entry;
            if (entry) {
                RedrawMouseOverTint(entry);
                StageEntry* hovered = hoveredEntry;
                unsigned creatureId = hovered->creature;
                CCCreature* creature = g_clientExoApp->GetCreatureById(creatureId);
                if (creature) {
                    *mouseOverName.GetValueAddress() =
                        *static_cast<ECBase::ECString*>(creature->GetNameText());
                    mouseOverName.NotifyObservers();
                    ECBase::ECString label = *LocString(0x4f7b7U).GetText();
                    CCCreatureStats* stats = creature->stats.Get();
                    *mouseOverDescription.GetValueAddress() = label + L" "
                        + ECBase::ECString(static_cast<long>(creature->GetLevel()), 0)
                        + L" " + stats->GetStringAttr_0x7C();
                    mouseOverDescription.NotifyObservers();
                }
            }
        }
        for (unsigned i = 0; i < entries.InlineSize(); ++i)
            entries[i].Update(dt);
        UpdateCamera(dt);
        scratchWaypoint->SetPosition(&cameraRig->finalPosition, false);
        g_lodManager.Update(dt);
        VfxManager::Get()->Update(dt, false);
        UpdateInputContext();
        CCModule* module = g_clientExoApp->GetModule();
        module->overrideArea->Update(dt);
    }
}
