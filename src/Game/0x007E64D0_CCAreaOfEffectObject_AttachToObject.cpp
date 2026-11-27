#include "CCAreaOfEffectObject.h"
#include "CClientExoApp.h"
#include "CGameObjectArray.h"
#include "CCCreature.h"

extern const unsigned int DAT_00B5940C;
extern const bool DAT_00B59409;

template<> void std::vector<unsigned int>::push_back(const unsigned int& value);

static __forceinline CCCreature* LookupCreature(CGameObjectArray* objects, unsigned int id, CGameObject*& raw)
{
    if (objects->GetGameObject(id, reinterpret_cast<int*>(&raw)) == DAT_00B59409 && raw)
        return raw->GetCreature();
    return 0;
}

// FUNCTION: 0x007E64D0
void CCAreaOfEffectObject::AttachToObject(unsigned int ownerId)
{
    struct {
        CGameObject* raw;
        unsigned int key;
    } locals;

    if (attachedToId != DAT_00B5940C) {
        CCCreature* oldOwner = LookupCreature(g_clientExoApp->objectArray, attachedToId, locals.raw);
        if (oldOwner) {
            locals.key = CGameObject_data.Get();
            reinterpret_cast<ECBase::ECDynArray<void*>&>(oldOwner->ownedAreasOfEffect).RemoveValue(
                reinterpret_cast<void*&>(locals.key));
            oldOwner->RemoveAttachedObject(CGameObject_data.Get());
        }
    }

    CCCreature* owner = LookupCreature(g_clientExoApp->objectArray, ownerId, locals.raw);
    if (owner) {
        locals.key = CGameObject_data.Get();
        if (owner->ownedAreasOfEffect.IndexOf(locals.key) == -1)
            owner->ownedAreasOfEffect.push_back(locals.key);
        owner->AddAttachedObject(CGameObject_data.Get());
        if (g_clientExoApp->GetGameMode() == 9) {
            locals.key = CGameObject_data.Get();
            owner->triggerSet.FindOrAppend(locals.key);
        }
    }
    attachedToId = ownerId;
}
