#include "Abilities.h"
#include "AIMaster.h"
#include "CClientExoApp.h"
#include "CProjectile.h"
#include "CScriptEvent.h"
#include "Quaternion.h"

template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

// FUNCTION: 0x007E71C0
void CProjectile::QueueAbilityCastImpact(CGameObject* receiver, ECBase::ECDynArray<unsigned int>* hitObjects)
{
    Quaternion rotation;
    __declspec(align(16)) Math::Vector4f yAxis;
    CastRecord* piVar1 = GetCastRecord();
    CScriptEvent* ev = new CScriptEvent();
    ev->type = 0x1f;
    ev->creator = CGameObject_data.Get();
    ev->SetObject(0, eventTargetId);
    ev->SetObject(1, 0xffffffff);
    Abilities* ab = (Abilities*)receiver->GetCreature();
    if (ab != 0) {
        // The legacy caller also passes the ability context in ECX; the
        // callee consumes the same four stack arguments as the static API.
        typedef bool (__thiscall *LegacySetItem)(Abilities*, void*, int, int, int);
        reinterpret_cast<LegacySetItem>(&Abilities::SetItemObjectForAbility)(ab, ev, piVar1->ability, piVar1->itemId, 1);
    }
    ev->SetInteger(0, piVar1->ability);
    ev->SetInteger(1, piVar1->result);
    ev->SetVector(0, &position);
    ev->SetVector(1, (Math::Vector4f*)GetModelRotation(&rotation)->GetYAxis((Vector3*)&yAxis));
    if (hitObjects == 0) {
        ev->SetObject(2, piVar1->targetId);
    } else {
        unsigned int i = 0;
        if (hitObjects->size() > 0) {
            unsigned int count;
            do {
                ev->SetObject(i + 2, (*hitObjects)[i]);
                i = i + 1;
                count = hitObjects->size();
            } while (i < count);
        }
    }
    ev->ownScript = L"ability_core";
    g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0,
        receiver->CGameObject_data.Get(),
        receiver->CGameObject_data.Get(),
        10, (int)ev);
}
