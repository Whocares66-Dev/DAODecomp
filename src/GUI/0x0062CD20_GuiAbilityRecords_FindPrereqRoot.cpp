#include "SmartData/Attribute.h"
// Candidate for 0x0062CD20 GuiAbilityRecords::FindPrereqRoot.



class GuiAbilityRecords {
public:
    char pad0[0x168];
    SmartData::Attribute<unsigned, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
    static GuiAbilityRecords* Find(unsigned int id);
};

// FUNCTION: 0x0062CD20
unsigned int __cdecl GuiAbilityRecords_FindPrereqRoot(unsigned int abilityId, int maxSteps)
{
    GuiAbilityRecords* rec = GuiAbilityRecords::Find(abilityId);
    if (rec == 0) {
        return abilityId;
    }
    int steps = maxSteps;
    while (rec != 0) {
        if (steps == 0) {
            break;
        }
        if (rec->attr.Get() == 0) {
            break;
        }
        steps = steps - 1;
        abilityId = rec->attr.Get();
        rec = GuiAbilityRecords::Find(abilityId);
    }
    return abilityId;
}
