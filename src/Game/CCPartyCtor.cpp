#include "CCParty.h"
#include "Backpack.h"
#include "C2DASource.h"
#include "CClientExoApp.h"
#include "CGameObjectArray.h"
#include "CKeyboardLCD.h"
#include "CRules.h"
#include "HideAlertMessage.h"
#include "HideUberAlertMessage.h"
#include "Inventory.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Money.h"
#include "PartyFollow.h"
#include "PlotItems.h"
#include "SmartData/Attribute.h"
#include "SmartData/ObjectIDArrayMemberLookup.h"
#include "SmartData/ObjectIDMemberLookup.h"
#include "SmartData/TokenManager.h"

extern unsigned char DAT_00B59405;
extern CRules *g_rules;

template <> void std::vector<unsigned int>::_Tidy() throw();
template <> void std::vector<CCCreature *>::_Tidy() throw();
template <> void std::vector<PartyPickerEntry *>::_Tidy() throw();
template <> void std::vector<PartyMemberApproval *>::_Tidy() throw();
template <> void std::vector<SmartData::Attribute<bool> >::_Tidy() throw();
template <> void std::vector<unsigned int>::resize(unsigned int);

typedef stdext::hash_map<unsigned int, FollowerInfo, ECBase::ECHashParams<unsigned int> > FollowerMap;
template <class K, class V, class P>
inline ECBase::ECHashMap<K, V, P>::ECHashMap(V value)
    : Base(typename Base::key_compare(), typename Base::allocator_type()), defaultKey(), defaultValue(value)
{
}

template __declspec(noinline) FollowerMap::hash_map(const FollowerMap::key_compare &,
                                                    const FollowerMap::allocator_type &);

static __forceinline void RegisterRootToken(const ECBase::ECString &name, SmartData::IAttribute *attr)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    const unsigned int hash = Crc32Wide(name.c_str(), name.size());
    tm->SetRoot(hash, attr);
    tm->tokens.SetMemberName(const_cast<ECBase::ECString *>(&name), hash);
}

// FUNCTION: 0x0063A3C0
CCParty::CCParty(int playerId, unsigned int objectId)
    : CGameObject(DAT_00B59405, objectId), unkC4(0), members(ECBase::ECDynArray<unsigned int>(0)),
      memberSelected(ECBase::ECDynArray<SmartData::Attribute<bool> >(0)), summons(ECBase::ECDynArray<unsigned int>(0)),
      summonSelected(ECBase::ECDynArray<SmartData::Attribute<bool> >(0)), unk138(ECBase::ECDynArray<unsigned int>(0)),
      selectedChar(0xffffffff), selectedCreatures(ECBase::ECDynArray<CCCreature *>(0)), maxMembers(4),
      controlledIdAcrossLoad(0xffffffff), sideFlipTimer(0.0f), poolMembers(ECBase::ECDynArray<unsigned int>(0)),
      partyPickerList(ECBase::ECDynArray<PartyPickerEntry *>(0)), trackedCreatures(ECBase::ECDynArray<unsigned int>(0)),
      followerStates(FollowerInfo()), approval(ECBase::ECDynArray<PartyMemberApproval *>(0)), unk320(0.0f),
      unk324(0.0f), unk328(0.0f), storedItems(PartyStoredItem()), formationSide(1), runWalk(1), inventoryFullFlag(0),
      inventoryFullTelemetrySent(false)
{
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    CGameObject_data.Set(objects->AddObject(CGameObject_data.Get(), reinterpret_cast<GameObject *>(this)));
    joinGroupId = 0;
    leader.Set(0xffffffff);
    hero.Set(0xffffffff);
    plotManager = 0;
    partyFollow = new PartyFollow();
    followAccumulator = 0.0f;
    owningPlayerId = playerId;
    inventory = new Inventory(CGameObject_data.Get(), 9, 12);

    AddNamedMember(L"Leader", &leader);
    AddNamedMember(L"Hero", &hero);
    AddNamedMember(L"Members", &members);
    AddNamedMember(L"MemberSelected", &memberSelected);
    AddNamedMember(L"Summons", &summons);
    AddNamedMember(L"SummonSelected", &summonSelected);
    AddNamedMember(L"PoolMembers", &poolMembers);
    AddNamedMember(L"SelectableMemberCount", &selectableMemberCount);
    AddNamedMember(L"SelectedCount", &selectedCount);
    AddNamedMember(L"InCamp", &inCamp);

    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup> *membersAttr = &members;
    membersAttr->GetValueAddress()->resize(4);
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool> >, SmartData::IndexedMemberLookup>
        *memberSelectedAttr = &memberSelected;
    memberSelectedAttr->GetValueAddress()->Resize(4);
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup> *summonsAttr = &summons;
    summonsAttr->GetValueAddress()->resize(4);
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool> >, SmartData::IndexedMemberLookup>
        *summonSelectedAttr = &summonSelected;
    summonSelectedAttr->GetValueAddress()->Resize(4);

    AddNamedMember(L"Backpack", &inventory->backpack);
    AddNamedMember(L"BackpackSize", &inventory->backpack.Get()->itemCount);
    AddNamedMember(L"BackpackMaxSize", &inventory->backpack.Get()->maxItems);
    AddNamedMember(L"BackpackSort", &inventory->backpack.Get()->sortMode);
    AddNamedMember(L"PlotItems", &inventory->plotItems);
    AddNamedMember(L"Money", &inventory->money);
    AddNamedMember(L"TrackedCreatures", &trackedCreatures);
    AddNamedMember(L"Alerts", &notifications.alerts);
    AddNamedMember(L"UberAlerts", &notifications.uberAlerts);
    AddNamedMember(L"CapturedOnDeath", &capturedOnDeath);
    AddNamedMember(L"AutoLevelDefault", &autoLevelDefault);
    AddNamedMember(L"QuickbarLocked", &quickbarLocked);
    AddNamedMember(L"HoldPositions", &holdPositions);
    AddNamedMember(L"QuickbarExpandValue", &quickbarExpandValue);
    AddNamedMember(L"PartyPickerList", &partyPickerList);
    AddNamedMember(L"PartyPickerGUIStatus", &partyPickerGuiStatus);
    AddNamedMember(L"MaxMembers", &maxMembers);
    AddNamedMember(L"SurvivalSkill", &survivalSkill);
    AddNamedMember(L"Approval", &approval);

    RegisterRootToken(L"SelectedChar", &selectedChar);

    MessageFactoryRegistry::Get()->RegisterText<HideAlertMessage>(L"HideAlertMessage");
    MessageFactoryRegistry::Get()->RegisterText<HideUberAlertMessage>(L"HideUberAlertMessage");

    heroEquipmentChanged = 1;

    C2DASource *limitsTable = g_rules->gdaStore->FindTable(0x62);
    C2DASource *thresholdTable = g_rules->gdaStore->FindTable(0xa4);
    if (limitsTable != 0 && thresholdTable != 0)
    {
        float maximum;
        if (limitsTable->GetFloatByRowId(0x13, 0x61d4debf, &maximum))
        {
            int rowCount = thresholdTable->vf14();
            for (int i = 0; i < rowCount; ++i)
            {
                int threshold;
                if (!thresholdTable->GetIntByRowIndex(i, 0xa0f02e99, &threshold))
                {
                    break;
                }
                if (threshold > static_cast<int>(maximum))
                {
                    break;
                }
                unkC4 = i;
            }
        }
    }

    g_clientExoApp->keyboard.ShowLoading();
}
