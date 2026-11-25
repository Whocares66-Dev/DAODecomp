#include "SmartData/Attribute.h"
// Candidate for 0x0062AA20 CreatureAbilities::HasItemAbilitySource.

#include "Stub.h"



class AbilityInstance {
public:
    char pad0[0xb8];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> value;
    void* FindInList(int abilityId, void* instanceList, void* itemTag);
};

class CreatureAbilities {
public:
    char pad0[0x40];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> spells;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> talents;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> skills;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> itemAbilities;
    void* GetInstanceList(unsigned int abilityType);
    bool HasItemAbilitySource(int abilityId, void* itemTag, int itemId);
};

// FUNCTION: 0x0062AA20
bool CreatureAbilities::HasItemAbilitySource(int abilityId, void* itemTag, int itemId)
{
    AbilityInstance* ai = (AbilityInstance*)((AbilityInstance*)this)->FindInList(abilityId, ((Stub*)GetInstanceList(4))->GetAddress_0xC(), itemTag);
    if (ai != 0) {
        SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* a = &ai->value;
        if (a->Get() != 0xffffffff) {
            int want = itemId;
            if (want == -1 || a->Get() == (unsigned int)want) {
                return true;
            }
        }
    }
    return false;
}
