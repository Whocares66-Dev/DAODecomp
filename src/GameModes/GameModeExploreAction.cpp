#include "C2DASource.h"
#include "CCCombatData.h"
#include "CCCreature.h"
#include "CCModule.h"
#include "CCObject.h"
#include "CCParty.h"
#include "CCPlaceable.h"
#include "CClientExoApp.h"
#include "CRules.h"
#include "CameraControllerExplore.h"
#include "EclipseGame.h"
#include "GameModeController.h"
#include "GameModeExplore.h"
#include "GdaStore.h"
#include "OnlineFeatures.h"
#include "Orders.h"

extern ECBase::ECString g_partyPickerName;
extern ECBase::ECString g_emptyString;
extern CClientExoApp *g_clientExoApp;
extern CRules *g_rules;

// GameModeExplore and ClientScriptCommand both pass the controller's orders object in ECX.
// Orders.h declares the callees without that unused receiver.
typedef void(__thiscall *TalkOrder)(void *, unsigned int, unsigned int, const ECBase::ECString *);
typedef void(__thiscall *AttackOrder)(void *, unsigned int, unsigned int);
typedef void(__thiscall *UseObjectOrder)(void *, unsigned int, unsigned int, unsigned short);

template <> CCCreature *&ECBase::ECDynArray<CCCreature *>::operator[](unsigned int);
template <> void std::vector<CCCreature *>::_Tidy() throw();

template <> inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() throw()
{
    return this->value;
}

static __forceinline unsigned int ObjectIdOf(CCObject *object)
{
    return object->CGameObject_data.Get();
}

template <> __forceinline ECBase::ECDynArray<CCCreature *>::~ECDynArray()
{
}

// FUNCTION: 0x00712830
bool GameModeExplore::PerformActionOnTarget(void *objectPtr, int action, int extra)
{
    CCParty *party = g_clientExoApp->GetParty();
    if (!party)
        return false;
    GameModeController *controller = g_clientExoApp->gameModeController;
    void *orders = controller->field_0xAC;
    ECBase::ECDynArray<CCCreature *> selected(0);
    switch (action)
    {
    case 3: {
        CCObject *target = static_cast<CCObject *>(objectPtr);
        party->GetSelectionFiltered(0x80, &selected);
        if (!selected.RawFirst() || selected.InlineSize() == 0)
            return false;
        int id = ObjectIdOf(target);
        reinterpret_cast<TalkOrder>(&Orders::Talk)(orders, ObjectIdOf(selected[0]), id, &g_emptyString);
        if (EclipseGame::Get())
        {
            ECBase::ECString picker(g_partyPickerName);
            if (g_clientExoApp->GetModule())
                picker = g_clientExoApp->GetModule()->GetPartyPicker();
            GdaStore *store = g_rules->gdaStore;
            C2DASource *table = store->FindTableByName(&picker);
            CCParty *pool = g_clientExoApp->GetParty();
            CCCreature *creature = g_clientExoApp->GetCreatureById(id);
            if (table && pool && creature && pool->IsInPartyPool(id))
            {
                ECBase::ECString name(creature->tagText);
                int count = table->vf14();
                for (int i = 0; i < count; ++i)
                {
                    ECBase::ECString value;
                    if (table->GetStringByRowIndex(i, 0x88578372, &value) && name == value)
                    {
                        ECBase::ECString companion = value.CheckedSubstring(8, -1);
                        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME', 'FCON', &companion, 0);
                        break;
                    }
                }
            }
        }
        CameraControllerExplore *camera = g_clientExoApp->gameModeController->cameraController;
        if (camera)
        {
            CCCreature *actor = selected[0];
            camera->vf28(ObjectIdOf(actor), reinterpret_cast<int>(&target->position));
            return true;
        }
        break;
    }
    case 4: {
        CCObject *target = static_cast<CCObject *>(objectPtr);
        party->GetSelectionFiltered(0x80, &selected);
        for (unsigned int i = 0; i < selected.InlineSize(); ++i)
        {
            int id = ObjectIdOf(target);
            reinterpret_cast<AttackOrder>(&Orders::Attack)(orders, ObjectIdOf(*selected.GetOrDefault(i)), id);
            CCCreature *creature = g_clientExoApp->GetCreatureById(ObjectIdOf(*selected.GetOrDefault(i)));
            if (creature)
            {
                CCCombatData *combat = creature->combatData;
                if (combat)
                    combat->attackTargetId = ObjectIdOf(target);
            }
        }
        return true;
    }
    case 8: {
        CCCreature *corpse = static_cast<CCObject *>(objectPtr)->GetCreature();
        if (corpse && corpse->IsDead() && corpse->bodyBagId != -1)
        {
            CCPlaceable *bodyBag = g_clientExoApp->GetPlaceableById(corpse->bodyBagId);
            if (bodyBag)
                objectPtr = bodyBag;
        }
        party->GetSelectionFiltered(0x80, &selected);
        CCObject *useTarget = static_cast<CCObject *>(objectPtr);
        if (selected.RawFirst() && selected.InlineSize() != 0 && useTarget->GetAction(extra))
        {
            int id = ObjectIdOf(useTarget);
            int creature = ObjectIdOf(selected[0]);
            reinterpret_cast<UseObjectOrder>(&Orders::UseObject)(orders, creature, id, useTarget->GetAction(extra));
            CameraControllerExplore *camera = g_clientExoApp->gameModeController->cameraController;
            if (camera)
            {
                CCCreature *actor = selected[0];
                camera->vf28(ObjectIdOf(actor), reinterpret_cast<int>(&useTarget->position));
                return true;
            }
        }
        return true;
    }
    case 5:
        if (g_clientExoApp->GetParty())
        {
            int id = ObjectIdOf(static_cast<CCObject *>(objectPtr));
            g_clientExoApp->GetParty()->Select(id, false);
        }
        return true;
    case 6:
        if (g_clientExoApp->GetParty())
        {
            int id = ObjectIdOf(static_cast<CCObject *>(objectPtr));
            g_clientExoApp->GetParty()->Deselect(id);
        }
        break;
    default:
        return false;
    }
    return true;
}
