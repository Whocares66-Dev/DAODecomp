#include "CCCreatureStats.h"
#include "CreatureAbilities.h"

class CCCreature {
public:
    void OnManaStaminaChanged(float oldValue);
    void OnHealthChanged(float oldValue, int flag);
};

// From src/Game/0x00719A00_CCCreatureStats_NotifyPropertyChanged.cpp
// FUNCTION: 0x00719A00
void CCCreatureStats::NotifyPropertyChanged(int property, float oldValue, int flag) {
    CCCreature* c = creature;
    if (c != 0) {
        switch (property) {
        case 7:
            c->OnHealthChanged(oldValue, flag);
            break;
        case 8:
            c->OnManaStaminaChanged(oldValue);
            break;
        }
    }
}

// From src/Game/0x00719A70_CCCreatureStats_GetAbilityGuiInfo.cpp
// FUNCTION: 0x00719A70
void* CCCreatureStats::GetAbilityGuiInfo(int ability, int flag) {
    if (creatureAbilities != 0) {
        return creatureAbilities->FindInstance(ability, (void*)flag);
    }
    return 0;
}

// From src/Game/0x00719AB0_CCCreatureStats_RebuildQuickbar.cpp
// FUNCTION: 0x00719AB0
void CCCreatureStats::RebuildQuickbar() {
    if (creatureAbilities != 0) {
        creatureAbilities->RebuildMovieQuickSlots();
    }
}

// From src/Game/0x00719AE0_CCCreatureStats_SetQuickslotBar.cpp
// FUNCTION: 0x00719AE0
void CCCreatureStats::SetQuickslotBar(int bar) {
    if (creatureAbilities != 0 && bar != creatureAbilities->activeQuickbar && bar < 5) {
        creatureAbilities->activeQuickbar = bar;
        creatureAbilities->quickslotsDirty = true;
    }
}

// From src/Game/0x00719B30_CCCreatureStats_GuiAbilitiesAddIfNotOwner.cpp
// FUNCTION: 0x00719B30
void CCCreatureStats::GuiAbilitiesAddIfNotOwner(unsigned int arg, void* creature) {
    if (this->creature != creature) {
        CreatureAbilities* abilities = this->creatureAbilities;
        if (abilities != 0) {
            abilities->AddInstancesToStats(arg, creature);
        }
    }
}

// From src/Game/0x00719B50_CCCreatureStats_GuiAbilitiesRemoveIfOwner.cpp
// FUNCTION: 0x00719B50
void CCCreatureStats::GuiAbilitiesRemoveIfOwner(int arg, void* creature) {
    if (this->creature == creature) {
        CreatureAbilities* abilities = creatureAbilities;
        if (abilities != 0) {
            abilities->RemoveInstancesFromStats(arg, creature);
        }
    }
}

// From src/Game/0x0071C0A0_CCCreatureStats_HasAbilitySource.cpp
// FUNCTION: 0x0071C0A0
bool CCCreatureStats::HasAbilitySource(int ability, void* a2, int a3) {
    if (creatureAbilities != 0) {
        return creatureAbilities->HasItemAbilitySource(ability, a2, a3);
    }
    return HasAbility(ability, 0);
}
