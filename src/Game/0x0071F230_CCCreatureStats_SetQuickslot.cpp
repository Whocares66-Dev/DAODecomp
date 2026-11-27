#include "CCCreatureStats.h"
#include "CCCreature.h"
#include "CCItem.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CResRef.h"
#include "CRules.h"
#include "CreatureAbilities.h"
#include "QuickslotEntry.h"
#include "TutorialControl.h"

extern CRules* g_rules;
int GetAbilityType(unsigned int ability, int hint);

template<class K, class V>
bool Map<K, V>::Insert(const K& key, const V& value)
{
    return entries.insert(std::pair<const K, V>(key, value)).second;
}

// FUNCTION: 0x0071F230
void CCCreatureStats::SetQuickslot(unsigned int slot, int ability, ECBase::ECString tag, CResRef templ)
{
    if (!creatureAbilities) return;
    if (ability) {

    if (!tag.empty() && !templ.IsNotEmpty()) {
        if (creature) {
            CCItem* item = static_cast<CCItem*>(creature->FindAbilityItem(ability, &tag, false));
            if (item) templ.SetFromWString(item->wsA);
        }
        if (!templ.IsNotEmpty()) return;
    }

    int type = 0;
    g_rules->GetInt(1, ability, 0xacefc4c2, &type);
    if (type == 3) return;
    if (slot == 0xffffffff) {
        if (creatureAbilities->HasQuickslotFor(ability, &tag)) return;
        if (GetAbilityType(ability, 0) == 3) {
            slot = creatureAbilities->NextFreeQuickslot(9);
        } else {
            slot = creatureAbilities->NextFreeQuickslot(0);
        }
    }
    if (slot <= 0x31) {
    if (!tag.empty() && g_clientExoApp->GetModule() && g_clientExoApp->GetModule()->field_0x498) {
        TutorialControl* tutorial = g_clientExoApp->GetModule()->field_0x498;
        tutorial->SendEvent(0x428, 0);
    }

    Map<int, QuickslotEntry*>& bar = creatureAbilities->quickbars[creatureAbilities->activeQuickbar];
    QuickslotEntry* entry = bar.FindValue(reinterpret_cast<const int&>(slot));
    unsigned int oldAbility = 0;
    ECBase::ECString oldTag;
    if (entry) {
        oldAbility = entry->unk0;
        oldTag = entry->name;
    } else {
        entry = new QuickslotEntry;
        bar.Insert(reinterpret_cast<const int&>(slot), entry);
    }
    entry->unk0 = ability;
    entry->name = tag;
    entry->resRef.CopyLowered(templ);
    creatureAbilities->quickslotsDirty = true;
    if (oldAbility && GetAbilityType(oldAbility, 0) == 4 && !HasAbilitySource(oldAbility, &oldTag, -1)) {
        RemoveAbility(oldAbility, 4, &oldTag, 2);
    }
    }
    } else {
        creatureAbilities->ClearQuickslot(slot);
    }
}
