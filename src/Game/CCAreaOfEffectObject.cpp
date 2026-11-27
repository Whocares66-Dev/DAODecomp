#include "CCAreaOfEffectObject.h"
#include <xmmintrin.h>
#include "Quaternion.h"
#include "CCArea.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "CGameObjectArray.h"

namespace ECMemory {
void __cdecl Free(void* p);
}


class StateAnimator
{
public:
    virtual void vf00(int flags);
};

template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

template<> bool ECBase::ECDynArray<unsigned int>::VectorContains(const unsigned int& value);

template<> __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() throw() { return this->value; }

template<> void std::vector<unsigned int>::push_back(const unsigned int& value);

extern const unsigned int DAT_00B5940C;

extern const bool DAT_00B59409;

static __forceinline CCCreature* LookupCreature(CGameObjectArray* objects, unsigned int id, CGameObject*& raw)
{
    if (objects->GetGameObject(id, reinterpret_cast<int*>(&raw)) == DAT_00B59409 && raw)
        return raw->GetCreature();
    return 0;
}

// From src/Game/0x007E45E0_CCAreaOfEffectObject_FreeStateBuffers.cpp
// FUNCTION: 0x007E45E0
void CCAreaOfEffectObject::FreeStateBuffers()
{
    if (this->stateFlags != 0) {
        ECMemory::Free(this->stateFlags);
        this->stateFlags = 0;
    }
    if (this->stateAnimIds != 0) {
        ECMemory::Free(this->stateAnimIds);
        this->stateAnimIds = 0;
    }
    if (this->stateBuffer2 != 0) {
        ECMemory::Free(this->stateBuffer2);
        this->stateBuffer2 = 0;
    }
    if (this->stateBuffer1 != 0) {
        ECMemory::Free(this->stateBuffer1);
        this->stateBuffer1 = 0;
    }
    if (this->stateBuffer0 != 0) {
        ECMemory::Free(this->stateBuffer0);
        this->stateBuffer0 = 0;
    }
    if (this->stateAnimator != 0) {
        this->stateAnimator->vf00(1);
        this->stateAnimator = 0;
    }
}

// From src/Game/0x007E4720_CCAreaOfEffectObject_SetCreatorId.cpp
// FUNCTION: 0x007E4720
void CCAreaOfEffectObject::SetCreatorId(unsigned int creatorId)
{
    this->creatorId = creatorId;
}

// From src/Game/0x007E4730_CCAreaOfEffectObject_CornerFromLocal.cpp
// FUNCTION: 0x007E4730
void CCAreaOfEffectObject::CornerFromLocal(__m128* base, const Quaternion* q, float x, float y, __m128* out)
{
    float v[4];
    __declspec(align(16)) float r[4];
    v[0] = x;
    v[1] = y;
    v[2] = 0.0f;
    Vector3* rot = Quaternion::RotateVector(reinterpret_cast<Vector3*>(r), q, reinterpret_cast<const Vector3*>(v));
    __m128 sum = _mm_add_ps(*base, *(__m128*)rot);
    *out = sum;
}

// From src/Game/0x007E4780_CCAreaOfEffectObject_AIUpdate.cpp
// FUNCTION: 0x007E4780
void CCAreaOfEffectObject::AIUpdate(float arg)
{
    unsigned char index = 0;
    if (0 < this->stateCount) {
        unsigned int i = 0;
        do {
            if (this->stateFlags[i] > 0) {
                this->stateFlags[i] = 0;
                if (this->stateAnimIds[i] == 1) {
                    this->SetStateAnimation(2, index);
                }
            }
            index = index + 1;
            i = index;
        } while ((int)i < this->stateCount);
    }
    if (this->stateAnimator != 0 && this->stateAnimatorReady == 0) {
        this->stateAnimatorReady = 1;
    }
}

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
