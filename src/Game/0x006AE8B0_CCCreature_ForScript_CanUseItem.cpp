#include "CCCreature.h"
#include "CCItem.h"
#include "CCCreatureStats.h"
#include "CScriptEvent.h"
#include "CRules.h"
#include "C2DASource.h"
#include "VC8StringOperations.h"

extern CRules* g_rules;

namespace SmartData {
template<class T, template<class> class L, template<class> class S, class N>
__declspec(noinline) T Attribute<T, L, S, N>::Get()
{
    return this->value;
}
}

static __forceinline void DeliverItemEvent(CCCreature* creature, CScriptEvent*& event, const ECBase::ECString& name)
{
    creature->DeliverEventScript(event, const_cast<ECBase::ECString*>(&name));
}

// FUNCTION: 0x006AE8B0
bool CCCreature::ForScript_CanUseItem(CCItem* item)
{
    if (item != 0 && item->damaged.Get() == 0) {
        if (item->abilityId.Get() != 200000 && canChangeEquipment.Get() == 0) {
            if (stats.Get() != 0) {
                if (stats.Get()->IsQuickbarLocked())
                    return false;
            }
        }
        if (!item->IgnoresRequirements()) {
            int n = item->GetRequirementCount();
            for (int i = 0; i < n; i++) {
                if (!MeetsItemRequirement(item, i))
                    return false;
            }
        }
        C2DASource* table = g_rules->gdaStore->FindTable(0x6b);
        if (table != 0) {
            ECBase::ECDynArray<SmartData::Attribute<int> >* props = item->properties.GetValueAddress();
            unsigned int count = props->size();
            for (unsigned int i = 0; i < count; i++) {
                int kind = 0;
                table->GetIntByRowId((*props)[i].Get(), 0x4fe5e973, &kind);
                if (kind == 3) {
                    itemConditionResult = 0;
                    std::wstring text;
                    table->GetStringByRowId((*props)[i].Get(), 0x75784cde, &text);
                    int self = CGameObject_data.Get();
                    CScriptEvent* ev = new CScriptEvent();
                    ev->type = 0x46;
                    ev->creator = self;
                    ev->SetObject(0, item->CGameObject_data.Get());
                    ev->SetObject(1, self);
                    ev->SetInteger(0, (*props)[i].Get());
                    DeliverItemEvent(this, ev, text.c_str());
                    if (itemConditionResult == 0)
                        return false;
                }
            }
        }
        if (item->GetEquippableSlots() == 0 || HasEquippableSlotMatch(item)) {
            unsigned int have = item->reservations.size();
            if ((int)have >= item->stackSize.Get()) {
                unsigned int me = CGameObject_data.Get();
                if (!item->reservations.VectorContains(me))
                    return false;
            }
            return true;
        }
    }
    return false;
}
