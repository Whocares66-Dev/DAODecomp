#include "CClientExoApp.h"
#include "CCParty.h"
#include "CCCreature.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

extern CClientExoApp* g_clientExoApp;

template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

struct ActivePartyMember {
    CCCreature* creature;
    bool selected;
};

// Constructor of the RAII party-member list subclass of ECBase::ECDynArray<ActivePartyMember*>
// (paired with destructor 0x00770FA0 which calls DeleteAll(false), called on a 16-byte stack local
// in CameraControllerExplore::ResetBehind 0x00770FF0).
class ActivePartyList : public ECBase::ECDynArray<ActivePartyMember*> {
public:
    ActivePartyList();
};

// FUNCTION: 0x00770E80
ActivePartyList::ActivePartyList()
    : ECBase::ECDynArray<ActivePartyMember*>(0)
{
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        ECBase::ECDynArray<unsigned int>* selectedIds = &party->selectedIds;
        ECBase::ECDynArray<unsigned int>* activeIds = &party->activePartyIds;
        for (unsigned int i = 0; i < activeIds->size(); ++i) {
            CCCreature* creature = g_clientExoApp->GetCreatureById((*activeIds)[i]);
            if (creature != 0) {
                ActivePartyMember* entry = new ActivePartyMember();
                entry->creature = creature;
                unsigned int id = creature->CGameObject_data.Get();
                entry->selected = selectedIds->VectorContains(id);
                push_back(entry);
            }
        }
    }
}
