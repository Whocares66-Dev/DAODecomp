#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUIScene.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "CScriptEvent.h"
#include "AIMaster.h"

namespace SmartData {
template<class T, template<class> class L, template<class> class S, class N>
__declspec(noinline) T Attribute<T, L, S, N>::Get() throw()
{
    return this->value;
}
}

namespace ECBase {
template<class T>
__declspec(noinline) int ECDynArray<T>::IndexOf(const T& value)
{
    typename std::vector<T>::iterator it = std::find(this->begin(), this->end(), value);
    if (it == this->end()) {
        return -1;
    }
    return (int)(it - this->begin());
}
}

// FUNCTION: 0x0060EE60
void GUI::DragonAgeGUISystem::SelectAdjacentCharacter(int direction)
{
    CCParty* party = g_clientExoApp->GetParty();
    if (party == 0) {
        return;
    }
    ECBase::ECDynArray<unsigned int>* list;
    if (!party->IsInCamp()) {
        list = &party->activePartyIds;
    } else {
        list = party->poolMembers.GetValueAddress();
    }
    if (list == 0) {
        return;
    }
    unsigned int count = list->size();
    unsigned int index = (unsigned int)list->IndexOf(selectedChar.Get());
    if (index == 0xffffffff) {
        return;
    }
    unsigned int step = count + (unsigned int)direction;
    ECBase::ECDynArray<unsigned int>* summons = party->summons.GetValueAddress();
    do {
        index = (step + index) % count;
        if (!summons->VectorContains((*list)[index])) {
            if ((*list)[index] != 0xffffffff) {
                break;
            }
            if ((*list)[index] == selectedChar.Get()) {
                break;
            }
            if (party->ForScript_GetFollowerState((*list)[index]) == 3) {
                break;
            }
        }
    } while (true);

    SetSelectedChar(*(unsigned int*)list->At(index));
    GUIScene* scene = Scene(0);
    if (scene != 0 && scene->shown && g_clientExoApp != 0 && g_clientExoApp->GetModule() != 0) {
        CGameObject* mod = g_clientExoApp->GetModule();
        unsigned int moduleId = mod->CGameObject_data.Get();
        CScriptEvent* ev = new CScriptEvent();
        ev->type = 0x5f;
        ev->creator = moduleId;
        ev->SetObject(0, *(unsigned int*)list->At(index));
        AIMaster* ai = g_clientExoApp->aiMaster;
        if (ai != 0) {
            ai->DeliverNow(moduleId, moduleId, 10, ev);
        }
    }
}
