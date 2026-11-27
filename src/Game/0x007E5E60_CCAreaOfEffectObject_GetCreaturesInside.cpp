#include "CCAreaOfEffectObject.h"
#include "CCArea.h"
#include "CCCreature.h"
#include "CClientExoApp.h"

template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
template<> void std::vector<unsigned int>::push_back(const unsigned int& value);

// FUNCTION: 0x007E5E60
void CCAreaOfEffectObject::GetCreaturesInside(void* outIds)
{
    CCArea* area = this->GetArea();
    if (area != 0) {
        unsigned int i = 0;
        ECBase::ECDynArray<unsigned int>& ids = area->creatures;
        unsigned int count = ids.size();
        if (count > 0) {
            do {
                CCCreature* c = g_clientExoApp->GetCreatureById(ids[i]);
                if (c != 0) {
                    const unsigned int trigger = CGameObject_data.Get();
                    const bool inside = c->IsInsideTriggerOrAOE(trigger);
                    if (inside) {
                        unsigned int value = c->CGameObject_data.Get();
                        std::vector<unsigned int>* out = reinterpret_cast<std::vector<unsigned int>* volatile&>(outIds);
                        out->push_back(value);
                    }
                }
                i = i + 1;
                count = ids.size();
            } while (i < count);
        }
    }
}
