#include "CCCreature.h"
#include "CClientExoApp.h"

template<class T, template<class> class L, template<class> class S, class N>
T SmartData::Attribute<T, L, S, N>::Get() throw()
{
    return this->value;
}

// FUNCTION: 0x006AE100
unsigned char CCCreature::UpdateTriggerSet(ECBase::ECDynArray<unsigned int>* ids)
{
    bool changed = false;
    for (unsigned int i = 0; i < triggerSet.size(); ++i) {
        if (!ids->VectorContains(triggerSet[i])) {
            CCObject* obj = g_clientExoApp->GetObjectById(triggerSet[i]);
            if (obj != 0) {
                obj->RaiseEnterOrExitEvent(0, CGameObject_data.Get(), CGameObject_data.Get(), 0, 0);
                changed = true;
            }
        }
    }
    for (unsigned int i = 0; i < ids->size(); ++i) {
        unsigned int id = (*ids)[i];
        if (!triggerSet.VectorContains(id)) {
            CCObject* obj = g_clientExoApp->GetObjectById(id);
            if (obj != 0) {
                if (obj->vf0C() == 0 || !IsInConversation()) {
                    obj->RaiseEnterOrExitEvent(1, CGameObject_data.Get(), CGameObject_data.Get(), 0, 0);
                    changed = true;
                }
            }
        }
    }
    return changed;
}
