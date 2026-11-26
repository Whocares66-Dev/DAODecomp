#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
#include "CCCreatureStats.h"
// Candidate for 0x0062A980 CreatureAbilities::RemoveInstancesFromStats.

extern "C" void __cdecl _invalid_parameter_noinfo();

#include "Stub.h"



class AbilityInstance {
public:
    char pad0[0x58];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
};



class CreatureAbilities {
public:
    char pad0[0x40];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> spells;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> talents;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> skills;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> itemAbilities;
    void* GetInstanceList(unsigned int abilityType);
    void RemoveInstancesFromStats(unsigned int abilityType, void* creature);
};

// FUNCTION: 0x0062A980
void CreatureAbilities::RemoveInstancesFromStats(unsigned int abilityType, void* creature)
{
    ECBase::ECDynArray<AbilityInstance*>* arr =
        (ECBase::ECDynArray<AbilityInstance*>*)((Stub*)GetInstanceList(abilityType))->GetAddress_0xC();
    unsigned int count = arr->size();
    for (unsigned int i = 0; i < count; ++i) {
        AbilityInstance* ai = (*arr)[i];
        if (ai != 0) {
            AbilityInstance* inner = (AbilityInstance*)ai->attr.Get();
            if (inner != 0) {
                ((CCCreatureStats*)((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)creature + 0x7c4))->Get())
                    ->RemoveAbility(inner->attr.Get(), abilityType, 0, 3);
            }
        }
    }
}
