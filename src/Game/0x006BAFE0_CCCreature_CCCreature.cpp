#include "CCCreature.h"
#include "CClientExoApp.h"
#include "CAmbientDialogManager.h"
#include "VfxManager.h"
#include "SoundManager.h"
#include "CCPlayer.h"
#include "CCParty.h"
#include "AIMaster.h"
#include "ClientAIMaster.h"
#include "CCPlaceable.h"
#include "CCModule.h"
#include "FloatyLayer.h"
#include "FormPackage.h"
#include "PortraitProperties.h"
#include "CCCreatureStats.h"
#include "PartyTactics.h"
#include "Equipment.h"
#include "Inventory.h"
#include "CAppearance.h"
#include "CCCombatData.h"
#include "PortraitRenderer.h"
#include "PlayerSteering.h"
#include "LookAt.h"
#include "SubActionProgress.h"
#include "SoundEventInstance.h"

template <> void std::vector<void *>::_Tidy() throw();
template <> void std::vector<unsigned int>::_Tidy() throw();
template <> void ECBase::ECDynArray<unsigned int>::RemoveValue(const unsigned int &value);

template <class T, template <class> class L> static __forceinline void DeleteAttribute(SmartData::Attribute<T *, L> &a)
{
    if (a.Get())
    {
        delete a.Get();
        a.Set(0);
    }
}

static __forceinline void RemoveNamedMember(SmartData::IAttribute *self, const ECBase::ECString &name)
{
    self->RemoveMember(self->GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

// FUNCTION: 0x006BAFE0
CCCreature::~CCCreature()
{
    attributes.GetValueAddress()->DestroyAll(false);
    classRanks.GetValueAddress()->DestroyAll(false);
    heroicStats.GetValueAddress()->DestroyAll(false);
    heroicPartyStats.GetValueAddress()->DestroyAll(false);
    effectList.GetValueAddress()->DestroyAll(false);
    DeleteAttribute(portraitProperties);
    SetSelectionVfx(0, false);
    unsigned int id = CGameObject_data.Get();
    CAmbientDialogManager::Get()->Clear(id, false, 1);
    CCPlayer *player = g_clientExoApp->player;
    if (player && player->party)
    {
        CCParty *party = player->party;
        party->Remove(CGameObject_data.Get(), true);
        party->RemoveFromPartyPool(CGameObject_data.Get(), true);
    }
    if (CCObject::GetArea())
    {
        RemoveFromArea();
    }
    unsigned int corpseId = CGameObject_data.Get();
    s_pendingCorpseIds.RemoveValue(corpseId);
    if (bodyBagId != ~0u)
    {
        CCPlaceable *bag = g_clientExoApp->GetPlaceableById(bodyBagId);
        if (bag && bag->isBodyBag)
        {
            bag->RemoveFromArea();
            delete bag;
        }
    }
    if (appearance)
    {
        delete appearance;
        appearance = 0;
    }
    if (appearanceSnapshot)
    {
        delete appearanceSnapshot;
        appearanceSnapshot = 0;
    }
    DeleteAttribute(stats);
    AIMaster *ai = g_clientExoApp->aiMaster;
    if (ai)
    {
        ai->ClearAILevel(this);
    }
    CCModule *module = g_clientExoApp->GetModule();
    if (module)
    {
        module->RemoveNamedSlot(&tagText, CGameObject_data.Get());
    }
    DeleteAttribute(equipment);
    DeleteAttribute(inventory);
    if (combatData)
    {
        delete combatData;
        combatData = 0;
    }
    DeleteAttribute(tactics);
    if (portraitRenderer)
    {
        delete portraitRenderer;
        portraitRenderer = 0;
    }
    CCObject::SetPlotGiver(false);
    DestroyPhysicsController();
    if (playerSteering)
    {
        delete playerSteering;
        playerSteering = 0;
    }
    if (lookAt)
    {
        delete lookAt;
        lookAt = 0;
    }
    ReleaseAnimationState();
    unsigned int objectId = CGameObject_data.Get();
    VfxManager::Get()->RemoveEffectsOfObject(objectId, false);
    delete subActionProgress;
    if (g_clientExoApp)
    {
        ClientAIMaster *clientAi = g_clientExoApp->clientAIMaster;
        if (clientAi)
        {
            clientAi->UnregisterObject(this);
        }
    }
    soundEmitter.StopAllInstances();
    soundEmitter2.StopAllInstances();
    if (soundSetName.size())
    {
        SoundManager::Get()->UnloadProject(&soundSetName, 0);
    }
    if (field_0x948)
    {
        delete field_0x948;
        field_0x948 = 0;
    }
    if (field_0x94C)
    {
        delete field_0x94C;
        field_0x94C = 0;
    }
    if (field_0x95C)
    {
        delete field_0x95C;
        field_0x95C = 0;
    }
    if (field_0x960)
    {
        delete field_0x960;
        field_0x960 = 0;
    }
    RemoveNamedMember(this, L"ActionProgress");
    if (interactionFloaty)
    {
        FloatyLayer::Get()->RemoveFloaty(interactionFloaty);
        interactionFloaty = 0;
    }
    FormPackage::ReleaseForCreatureTemplate(this);
}
