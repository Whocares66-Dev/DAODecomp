#include "CCObject.h"
#include "CClientExoApp.h"
#include "ObjectTimer.h"
#include "LodManager.h"
#include "ECBase/ECDynArray.h"

// no Journal header yet: the two members this calls
class Journal {
public:
    void RebuildPlotDestinations();  // 0x006F20E0
    void RebuildPlotGivers();        // 0x006F1FE0
};

// out of line in the exe: push_back 0x006F1340
template<> void std::vector<unsigned int>::push_back(const unsigned int& value);

// the ids of the objects a scene controls (unnamed upstream)
extern ECBase::ECDynArray<unsigned int> DAT_00C33C6C;
extern LodManager g_lodManager;

// FUNCTION: 0x00698CD0
void CCObject::SetActive(unsigned char active)
{
    if (active != 0 && this->active != 0 && this->deactivationPending != 0) {
        this->deactivationPending = 0;
        return;
    }
    bool changed = this->active != active;
    this->active = active;
    this->deactivationPending = 0;
    if (changed) {
        if (this->isPlotDestination != 0) {
            Journal* j = g_clientExoApp->GetJournal();
            j->RebuildPlotDestinations();
        }
        if (this->isPlotGiver != 0) {
            Journal* j = g_clientExoApp->GetJournal();
            j->RebuildPlotGivers();
        }
    }
    this->UpdateAILevel();
    if (active != 0) {
        if (this->sceneControlled != 0) {
            unsigned int id = CGameObject_data.Get();
            if (!g_clientExoApp->IsObjectInDialogOrCutscene(id)) goto lab;
        }
        this->SetVisible(1);
    } else {
        this->SetVisible(0);
    }
lab:
    if (this->sceneControlled != 0) {
        if (active != 0) {
            unsigned int id = CGameObject_data.Get();
            int idx = DAT_00C33C6C.IndexOf(id);
            if (idx == -1) {
                DAT_00C33C6C.push_back(id);
            }
            g_lodManager.bandPassTimer = -1.0f;
        } else {
            this->SetModelLodLevel(3);
            unsigned int id = CGameObject_data.Get();
            DAT_00C33C6C.RemoveValue(id);
        }
    }
    if (changed) {
        if (this->objectTimer != 0) {
            this->objectTimer->Update();
        }
        if (active != 0) {
            this->ResumeEffects();
            return;
        }
        this->RemoveVisualEffects();
        RemoveSyncEffects();
        this->ForScript_ClearAllCommands(1, 1);
    }
}
