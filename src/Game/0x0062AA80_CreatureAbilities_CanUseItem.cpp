#include "SmartData/Attribute.h"
// Candidate for 0x0062AA80 CreatureAbilities::CanUseItem.

#include "Stub.h"



class AbilityInstance {
public:
    char pad0[0xb8];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> value;
    void* FindInList(int abilityId, void* instanceList, void* itemTag);
};

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    bool ForScript_CanUseItem(void* item);
};

class CreatureAbilities {
public:
    void* GetInstanceList(unsigned int abilityType);
    bool CanUseItem(int abilityId, void* creature, void* tag);
};

// FUNCTION: 0x0062AA80
bool CreatureAbilities::CanUseItem(int abilityId, void* creature, void* tag)
{
    bool result = false;
    if (creature != 0) {
        AbilityInstance* ai = (AbilityInstance*)((AbilityInstance*)this)->FindInList(abilityId, ((Stub*)GetInstanceList(4))->GetAddress_0xC(), tag);
        if (ai != 0) {
            unsigned int id = ai->value.Get();
            void* item = g_clientExoApp->GetItemById(id);
            if (item != 0) {
                result = ((CCCreature*)creature)->ForScript_CanUseItem(item);
            }
        }
    }
    return result;
}
