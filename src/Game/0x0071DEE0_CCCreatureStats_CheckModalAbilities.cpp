#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#include "CCCreatureStats.h"
#include "CCCreature.h"
#include "CGameEffect.h"
#include "CRules.h"
#include "EffectsHolder.h"

extern CRules* g_rules;

template<> void std::vector<CGameEffect*>::_Tidy();

template<> __forceinline ECBase::ECDynArray<CGameEffect*>::~ECDynArray() {}

// FUNCTION: 0x0071DEE0
void CCCreatureStats::CheckModalAbilities(char autoCancel, unsigned int ability, char shapechange)
{
    CCCreatureStats* volatile owner = this;
    _ReadWriteBarrier();
    int modalGroup = 0;
    if (ability != 0) {
        g_rules->GetInt(1, ability, 0xe443acf6, &modalGroup);
    }
    unsigned int shapechangeAbility = 0;
    if (shapechange != 0) {
        ECBase::ECDynArray<CGameEffect*> effects(0);
        creature->GetAbilityEffects(&effects);
        for (unsigned int i = 0; i < effects.size(); ++i) {
            if (effects[i]->effectType == 0x3ec) {
                shapechangeAbility = effects[i]->abilityId;
                break;
            }
        }
    }
    ECBase::ECDynArray<int>* modes = &activeModalAbilities;
    if (modes != 0) {
        ability = 0;
        int modeGroup = 0;
        for (unsigned int i = 0; i < modes->size(); ++i) {
            unsigned int id = (*modes)[i];
            if (autoCancel != 0) {
                g_rules->GetInt(1, id, 0x56625c69, reinterpret_cast<int*>(&ability));
                if ((ability & 1) != 0) {
                    owner->creature->SwitchModalAbilityOff(id);
                    continue;
                }
            }
            if (modalGroup != 0) {
                g_rules->GetInt(1, id, 0xe443acf6, &modeGroup);
                if (modeGroup == modalGroup) {
                    owner->creature->SwitchModalAbilityOff(id);
                    continue;
                }
            }
            if (shapechange != 0 && shapechangeAbility != 0 && id != shapechangeAbility) {
                owner->creature->SwitchModalAbilityOff(id);
            }
        }
    }
}


