#include "PartyTactics.h"
#include "PartyTacticEntry.h"
#include "CCModule.h"
#include "CClientExoApp.h"

class CScriptEvent;
class TutorialControl {
public:
    void SendEvent(int type, CScriptEvent* ev);
};
extern CClientExoApp* g_clientExoApp;


// FUNCTION: 0x007AE4B0
bool PartyTactics::HandleMessage_LoadPresetMessage(void* message)
{
    int* msg = (int*)message;
    SmartData::Attribute<bool>* volatile dirtyPtr = &dirty;
    *(bool*)dirty.GetValueAddress() = false;
    if (msg[2] == 2) {
        *(bool*)enabled.GetValueAddress() = true;
        enabled.NotifyObservers();
        int index = msg[1];
        if (index >= 0) {
            ECBase::ECDynArray<SmartData::Attribute<int> >* ids =
                (ECBase::ECDynArray<SmartData::Attribute<int> >*)presetIdList.GetValueAddress();
            int count = ids->InlineSize();
            if (index < count) {
                SmartData::Attribute<int>* a = (SmartData::Attribute<int>*)ids->GetAt(index);
                int presetId = a->Get();
                if (presetId != 0) {
                    SetPresetId(presetId);
                    if (g_clientExoApp->GetModule() != 0 && g_clientExoApp->GetModule()->field_0x498 != 0) {
                        CCModule* m = g_clientExoApp->GetModule();
                        m->field_0x498->SendEvent(0x430, 0);
                    }
                }
            }
        }
    } else if (msg[2] == 1) {
        *(bool*)enabled.GetValueAddress() = true;
        enabled.NotifyObservers();
        int index = msg[1];
        if (index >= 0) {
            int count = customPresets.InlineSize();
            if (index < count) {
                ECBase::ECDynArray<PartyTacticEntry*>* src = (ECBase::ECDynArray<PartyTacticEntry*>*)customPresets.At(index);
                CopyEntryValues(tacticsList.GetValueAddress(), src);
                *(int*)presetIndex.GetValueAddress() = msg[1];
                *(int*)presetType.GetValueAddress() = 1;
                presetType.NotifyObservers();
                presetIndex.NotifyObservers();
                tacticsList.NotifyObservers();
                if (g_clientExoApp->GetModule() != 0 && g_clientExoApp->GetModule()->field_0x498 != 0) {
                    CCModule* m = g_clientExoApp->GetModule();
                    m->field_0x498->SendEvent(0x430, 0);
                }
            }
        }
    } else {
        *(bool*)enabled.GetValueAddress() = false;
        enabled.NotifyObservers();
        *(int*)presetIndex.GetValueAddress() = 0;
        *(int*)presetType.GetValueAddress() = 0;
        presetType.NotifyObservers();
        presetIndex.NotifyObservers();
        ECBase::ECDynArray<PartyTacticEntry*>* list = tacticsList.GetValueAddress();
        for (unsigned int i = 0; i < ((std::vector<unsigned int>*)list)->size(); ++i) {
            (*list)[i]->Reset();
            SmartData::Attribute<bool>& flag = (*list)[i]->enabled;
            flag.Set(false);
        }
        tacticsList.NotifyObservers();
    }
    dirtyPtr->NotifyObservers();
    return true;
}
// end
