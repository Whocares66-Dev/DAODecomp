#include "CCAreaOfEffectObject.h"
#include "CCArea.h"
#include "CCCreature.h"
#include "CClientExoApp.h"

template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
template<> bool ECBase::ECDynArray<unsigned int>::VectorContains(const unsigned int& value);
template<> __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() throw() { return this->value; }

// FUNCTION: 0x007E5560
void CCAreaOfEffectObject::ExitListedCreatures(int unused)
{
    ECBase::ECDynArray<unsigned int>& list = GetArea()->creatures;
    for (unsigned int i = 0; i < list.size(); ++i) {
        CCCreature* creature = g_clientExoApp->GetCreatureById(list[i]);
        if (creature != 0 && ContainsPoint(&creature->position.x) != 0) {
            if (creature->triggerSet.VectorContains(CGameObject_data.Get())) {
                unsigned int key = CGameObject_data.Get();
                creature->triggerSet.RemoveValue(key);
                CCObject::RaiseEnterOrExitEvent(0, creatorId, creature->CGameObject_data.Get(), reinterpret_cast<void*>(abilityId), 1);
            }
        }
    }
}
