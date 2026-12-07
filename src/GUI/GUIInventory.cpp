#include "PCH/GUIPCH.h"
#include "OnlineFeatures.h"
#include "GUI/GUIInventory.h"
#include "GUI/GUIPaperdoll.h"
#include "GUI/ForceInventoryRefreshMessage.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/ScaleformManager.h"
#include "CCItem.h"
#include "CCParty.h"
#include "CCPlaceable.h"
#include "CClientExoApp.h"
#include "EclipseGame.h"
#include "ItemMove.h"
#include "ItemIteratorHandle.h"
#include "PortraitRenderer.h"
#undef GetObject
#include "SmartData/TokenManager.h"
#include "PartyBackpackChangedMessage.h"
#include "PartyPlotItemsChangedMessage.h"
#include "ContainerChangedMessage.h"
#include "SelectedGUICharacterChangedMessage.h"
#include "SetItemListFilterMessage.h"
#include "ClearNewlyAcquiredFlagMessage.h"
#include "SetBackpackSortMessage.h"
#include "MessageRegistry.h"
#include "Messages/DataStream.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

Messages::ClassInfo PartyPlotItemsChangedMessage::s_classInfo = {-1, 0};
unsigned int PartyPlotItemsChangedMessage::GetType::s_guard;

Messages::ClassInfo ContainerChangedMessage::s_classInfo = {-1, 0};
unsigned int ContainerChangedMessage::GetType::s_guard;

Messages::ClassInfo SelectedGUICharacterChangedMessage::s_classInfo = {-1, 0};
unsigned int SelectedGUICharacterChangedMessage::GetType::s_guard;

Messages::ClassInfo ClearNewlyAcquiredFlagMessage::s_classInfo = {-1, 0};
unsigned int ClearNewlyAcquiredFlagMessage::GetType::s_guard;

Messages::ClassInfo GUI::GUIInventory::s_classInfo = {-1, 0};

namespace GUI
{
void __fastcall WriteHeroStatsXml(GUIPaperdoll *p);

}

static __forceinline void ClearTokenObject(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    unsigned int h = tm->tokens.GetMemberId(const_cast<ECBase::ECString *>(&name));
    tm->ClearObject(h);
}

extern GUI::ScaleformManager *g_scaleformManager;

typedef SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup> ItemViewAttribute;

template <>
ECBase::ECString *SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                       SmartData::ObserverNotification>::GetValueAddress();
template <>
SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::~Attribute();
template <>
SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::
    Attribute(const SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                         SmartData::ObserverNotification> &);
template <> ItemViewAttribute::~Attribute();
template <> ItemViewAttribute::Attribute(const ItemViewAttribute &);

template <> inline __declspec(noinline) FilteredGroupedItemView **ItemViewAttribute::GetValueAddress()
{
    return &value;
}

// Defined in src/Game/CCCreatureTextHelpers.cpp (folds with 0x006BFB00).
template <> ECBase::ECString ItemViewAttribute::GetText();

template <> inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() const throw()
{
    return value;
}

static __forceinline CCPlaceable *FindTokenPlaceable(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    return static_cast<CCPlaceable *>(
        manager->GetObject(manager->tokens.GetMemberId(const_cast<ECBase::ECString *>(&name))));
}

static __forceinline bool IteratorValid(const ItemIteratorHandle &it)
{
    if (it.handle)
        return static_cast<ItemIteratorImpl *>(it.handle)->IsValidBool();
    return false;
}

static __forceinline CCItem *IteratorCurrent(const ItemIteratorHandle &it)
{
    return it.handle ? static_cast<ItemIteratorImpl *>(it.handle)->Current() : 0;
}

static __forceinline void IteratorNext(const ItemIteratorHandle &it)
{
    if (it.handle)
        static_cast<ItemIteratorImpl *>(it.handle)->Next();
}

static __forceinline Backpack *GetBackpack(Inventory *inventory)
{
    return inventory->backpack.Get();
}

static __forceinline PlotItems *GetPlotItems(Inventory *inventory)
{
    return inventory->plotItems.Get();
}

static __forceinline CCCreature *GetHeroCreature(CClientExoApp *app)
{
    return app->GetCreatureById(app->GetParty()->GetHero());
}

static __forceinline MessageRegistry *AsRegistry(GUI::GUIInventory *self)
{
    return reinterpret_cast<MessageRegistry *>(self);
}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, PartyBackpackChangedMessage,
                                                        &GUI::GUIInventory::HandleMessage>
    PartyBackpackChangedHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, PartyPlotItemsChangedMessage,
                                                        &GUI::GUIInventory::HandleMessage>
    PartyPlotItemsChangedHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, ContainerChangedMessage,
                                                        &GUI::GUIInventory::HandleMessage>
    ContainerChangedHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, SelectedGUICharacterChangedMessage,
                                                        &GUI::GUIInventory::HandleMessage>
    SelectedGUICharacterChangedHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, SetItemListFilterMessage,
                                                        &GUI::GUIInventory::HandleMessage>
    SetItemListFilterHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, GUI::ForceInventoryRefreshMessage,
                                                        &GUI::GUIInventory::HandleMessage>
    ForceInventoryRefreshHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, ClearNewlyAcquiredFlagMessage,
                                                        &GUI::GUIInventory::HandleMessage>
    ClearNewlyAcquiredFlagHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIInventory, SetBackpackSortMessage,
                                                        &GUI::GUIInventory::HandleMessage>
    SetBackpackSortHandler;

inline void *GUI::ForceInventoryRefreshMessage::GetType()
{
    if ((GUI::ForceInventoryRefreshMessage::GetType::s_guard & 1) == 0)
    {
        GUI::ForceInventoryRefreshMessage::GetType::s_guard |= 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x007306D0
void *PartyBackpackChangedMessage::Create()
{
    return new PartyBackpackChangedMessage();
}

// FUNCTION: 0x00730730
void *PartyPlotItemsChangedMessage::Create()
{
    return new PartyPlotItemsChangedMessage();
}

// FUNCTION: 0x00730790
void *ContainerChangedMessage::Create()
{
    return new ContainerChangedMessage();
}

// FUNCTION: 0x007307F0
void *SelectedGUICharacterChangedMessage::Create()
{
    return new SelectedGUICharacterChangedMessage();
}

// FUNCTION: 0x00730850
void *SetItemListFilterMessage::Create()
{
    return new SetItemListFilterMessage();
}

// FUNCTION: 0x007308D0
void *ClearNewlyAcquiredFlagMessage::Create()
{
    return new ClearNewlyAcquiredFlagMessage();
}

// FUNCTION: 0x00730950
void *SetBackpackSortMessage::Create()
{
    return new SetBackpackSortMessage();
}

// FUNCTION: 0x007309D0
void *PartyPlotItemsChangedMessage::GetType()
{
    if ((PartyPlotItemsChangedMessage::GetType::s_guard & 1) == 0)
    {
        PartyPlotItemsChangedMessage::GetType::s_guard = PartyPlotItemsChangedMessage::GetType::s_guard | 1;
        Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
    }
    return &s_classInfo;
}

// FUNCTION: 0x00730A00
void *PartyPlotItemsChangedMessage::Clone()
{
    return new PartyPlotItemsChangedMessage(*this);
}

// FUNCTION: 0x00730A70
void PartyPlotItemsChangedMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
    }
}

// FUNCTION: 0x00730A90
void *PartyPlotItemsChangedMessage::GetName()
{
    static ECBase::ECString s_name(L"PartyPlotItemsChangedMessage");
    return &s_name;
}

// FUNCTION: 0x00730B00
void *ContainerChangedMessage::GetType()
{
    if ((ContainerChangedMessage::GetType::s_guard & 1) == 0)
    {
        ContainerChangedMessage::GetType::s_guard = ContainerChangedMessage::GetType::s_guard | 1;
        Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
    }
    return &s_classInfo;
}

// FUNCTION: 0x00730B30
void *ContainerChangedMessage::Clone()
{
    return new ContainerChangedMessage(*this);
}

// FUNCTION: 0x00730BA0
void ContainerChangedMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
    }
}

// FUNCTION: 0x00730BC0
void *ContainerChangedMessage::GetName()
{
    static ECBase::ECString s_name(L"ContainerChangedMessage");
    return &s_name;
}

// FUNCTION: 0x00730C30
void *SetItemListFilterMessage::GetType()
{
    if ((SetItemListFilterMessage::GetType::s_guard & 1) == 0)
    {
        SetItemListFilterMessage::GetType::s_guard = SetItemListFilterMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x00730C60
void *SetItemListFilterMessage::Clone()
{
    return new SetItemListFilterMessage(*this);
}

// FUNCTION: 0x00730CD0
void SetItemListFilterMessage::InitType()
{
    if ((GetTypeGuard::s_guard & 1) == 0)
    {
        GetTypeGuard::s_guard = GetTypeGuard::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x00730CF0
void *SetItemListFilterMessage::GetName()
{
    static ECBase::ECString s_name(L"SetItemListFilterMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void SetItemListFilterMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&filterKey);
}

// FUNCTION: 0x00730D60
void *SetBackpackSortMessage::GetType()
{
    if ((SetBackpackSortMessage::GetType::s_guard & 1) == 0)
    {
        SetBackpackSortMessage::GetType::s_guard = SetBackpackSortMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x00730D90
void *SetBackpackSortMessage::Clone()
{
    return new SetBackpackSortMessage(*this);
}

// FUNCTION: 0x00730E00
void SetBackpackSortMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x00730E20
void *SetBackpackSortMessage::GetName()
{
    static ECBase::ECString s_name(L"SetBackpackSortMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void SetBackpackSortMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&sortMode);
}

// FUNCTION: 0x00730E90
void *SelectedGUICharacterChangedMessage::GetType()
{
    if ((SelectedGUICharacterChangedMessage::GetType::s_guard & 1) == 0)
    {
        SelectedGUICharacterChangedMessage::GetType::s_guard = SelectedGUICharacterChangedMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x00730EC0
void *SelectedGUICharacterChangedMessage::Clone()
{
    return new SelectedGUICharacterChangedMessage(*this);
}

// FUNCTION: 0x00730F30
void SelectedGUICharacterChangedMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x00730F50
void *SelectedGUICharacterChangedMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectedGUICharacterChangedMessage");
    return &s_name;
}

// FUNCTION: 0x00730FC0
void *ClearNewlyAcquiredFlagMessage::GetType()
{
    if ((ClearNewlyAcquiredFlagMessage::GetType::s_guard & 1) == 0)
    {
        ClearNewlyAcquiredFlagMessage::GetType::s_guard = ClearNewlyAcquiredFlagMessage::GetType::s_guard | 1;
        Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
    }
    return &s_classInfo;
}

// FUNCTION: 0x00730FF0
void *ClearNewlyAcquiredFlagMessage::Clone()
{
    return new ClearNewlyAcquiredFlagMessage(*this);
}

// FUNCTION: 0x00731060
void ClearNewlyAcquiredFlagMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
    }
}

// FUNCTION: 0x00731080
void *ClearNewlyAcquiredFlagMessage::GetName()
{
    static ECBase::ECString s_name(L"ClearNewlyAcquiredFlagMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void ClearNewlyAcquiredFlagMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&itemId);
}

// FUNCTION: 0x007310F0
GUI::GUIInventory::~GUIInventory()
{
    if (paperdoll != 0)
    {
        paperdoll->UnregisterToken();
        delete paperdoll;
    }
}

// FUNCTION: 0x00731250
Messages::ClassInfo *GUI::GUIInventory::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00731280
void GUI::GUIInventory::OnShow()
{
    if (paperdoll != 0)
    {
        delete paperdoll;
        paperdoll = 0;
    }
    if (!isContainer.Get())
    {
        paperdoll = new GUIPaperdoll(0x10e, 0x1cb);
        paperdoll->RegisterTokens();
        paperdoll->RefreshTokens();
        paperdoll->RegisterClass();
    }
    if (backpackView.Get() == 0)
    {
        FilteredGroupedItemView *view = new FilteredGroupedItemView(GetBackpack(g_clientExoApp->GetParty()->inventory));
        backpackView.Set(view);
        n0C4.Refresh();
    }
    ItemViewAttribute *plotItemsView = &plotItems;
    if (plotItemsView->Get() == 0)
    {
        FilteredGroupedItemView *view =
            new FilteredGroupedItemView(GetPlotItems(g_clientExoApp->GetParty()->inventory));
        plotItemsView->Set(view);
        n110.Refresh();
    }
    containerHasPlotItems.Set(false);
    if (isContainer.Get())
    {
        ItemViewAttribute *view = &containerView;
        if (view->Get() == 0)
        {
            CCPlaceable *container = FindTokenPlaceable(L"Container");
            if (container != 0)
            {
                view->Set(new FilteredGroupedItemView(container->inventory.Get()));
                container->PlayOpenContainerSound();
                view->Get()->SetFilterByKey(6);
                int plotCount = view->Get()->GetEntryCount();
                view->Get()->SetFilterByKey(0);
                int totalCount = view->Get()->GetEntryCount();
                if (plotCount == totalCount)
                    containerHasPlotItems.Set(true);
                n15C.Refresh();
            }
        }
    }
    n1A8.Refresh();
    GUIScene::OnShow();
    GuiMovie *movie = g_scaleformManager->FindMovie(*filename.GetValueAddress());
    CClientExoApp *app = g_clientExoApp;
    if (app->guiSystem != 0)
    {
        CCCreature *creature =
            app->GetCreatureById(static_cast<DragonAgeGUISystem *>(app->guiSystem)->selectedChar.Get());
        if (paperdoll != 0)
        {
            paperdoll->Refresh(creature, false, true);
            paperdoll->BindToMovie(movie);
            paperdoll->SetMode(0);
        }
    }
}

template <> inline unsigned int &ECBase::ECDynArray<unsigned int>::operator[](unsigned int n)
{
    if (n < InlineSize())
        return CheckedAt(n);
    return s_default;
}

// FUNCTION: 0x007315E0
void GUI::GUIInventory::Close()
{
    if (paperdoll != 0 && g_clientExoApp->GetParty() != 0 && g_onlineFeatures.isLoggedIn)
    {
        CClientExoApp *app = g_clientExoApp;
        CCCreature *creature = app->GetCreatureById(g_clientExoApp->GetParty()->GetHero());
        if (creature != 0)
        {
            GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
            if (gui != 0)
            {
                unsigned int a = creature->CGameObject_data.Get();
                if (a == gui->selectedChar.Get() && g_clientExoApp->GetParty()->heroEquipmentChanged)
                {
                    paperdoll->UpdateCharacterPortrait();
                    PortraitRenderer *r = creature->portraitRenderer;
                    if (r != 0)
                        r->SavePortraitImage(0);
                    g_clientExoApp->GetParty()->heroEquipmentChanged = false;
                }
            }
        }
    }
    if (paperdoll != 0)
    {
        WriteHeroStatsXml(paperdoll);
        paperdoll->ShutdownInstance();
        paperdoll->BindToMovie(0);
        paperdoll->UnregisterToken();
        if (paperdoll != 0)
        {
            delete paperdoll;
            paperdoll = 0;
        }
    }
    GUIScene::Close();
    n0C4.StopObservingAll();
    FilteredGroupedItemView *o1 = backpackView.Get();
    if (o1 != 0)
        delete o1;
    backpackView.Set(0);
    n110.StopObservingAll();
    FilteredGroupedItemView *o2 = plotItems.Get();
    if (o2 != 0)
        delete o2;
    plotItems.Set(0);
    n15C.StopObservingAll();
    FilteredGroupedItemView *o3 = containerView.Get();
    if (o3 != 0)
        delete o3;
    containerView.Set(0);
    n1A8.StopObservingAll();

    if (g_clientExoApp->GetParty() != 0)
    {
        CCParty *party = g_clientExoApp->GetParty();
        ECBase::ECDynArray<unsigned int> *ids = &party->activePartyIds;
        for (unsigned int i = 0; i < ids->size(); ++i)
        {
            CCCreature *c = g_clientExoApp->GetCreatureById(party->activePartyIds[i]);
            if (c != 0)
            {
                SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> *eqa = &c->equipment;
                Equipment *eq = eqa->Get();
                CCItem *a = eq->slots.ItemIn(0);
                eq = eqa->Get();
                CCItem *b = eq->slots.ItemIn(1);
                if (b != 0 && b->GetBaseItemType() != 3 && a == 0)
                {
                    c->Unequip(b);
                    c->Equip(b, 0, -1);
                }
            }
        }
    }
    isContainer.Set(false);
    activeFilterKey = 0;
    ClearTokenObject(L"Container");
}

// FUNCTION: 0x00731920
bool GUI::GUIInventory::HandleMessage_ForceInventoryRefreshMessage(const ForceInventoryRefreshMessage &)
{
    if (backpackView.Get() != 0)
    {
        (*backpackView.GetValueAddress())->Refresh(0);
        backpackView.NotifyObservers();
    }
    return true;
}

// FUNCTION: 0x00731960
bool GUI::GUIInventory::HandleMessage_PartyPlotItemsChangedMessage(const PartyPlotItemsChangedMessage &)
{
    if (plotItems.Get() != 0)
    {
        (*plotItems.GetValueAddress())->Refresh(0);
        plotItems.NotifyObservers();
    }
    return true;
}

// FUNCTION: 0x007319A0
bool GUI::GUIInventory::HandleMessage_ContainerChangedMessage(const ContainerChangedMessage &)
{
    if (containerView.Get() != 0)
    {
        (*containerView.GetValueAddress())->Refresh(0);
        containerView.NotifyObservers();
    }
    return true;
}

// FUNCTION: 0x007319E0
bool GUI::GUIInventory::HandleMessage_SelectedGUICharacterChangedMessage(const SelectedGUICharacterChangedMessage &)
{
    ItemViewAttribute *view = &backpackView;
    if (view->Get() != 0)
    {
        DragonAgeGUISystem *system = static_cast<DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
        if (g_clientExoApp->GetParty() != 0)
        {
            CCCreature *creature = GetHeroCreature(g_clientExoApp);
            if (paperdoll != 0 && heroSelected != 0 && g_clientExoApp->GetParty()->heroEquipmentChanged != 0 &&
                g_onlineFeatures.isLoggedIn)
            {
                paperdoll->UpdateCharacterPortrait();
                if (creature != 0 && creature->portraitRenderer != 0)
                    creature->portraitRenderer->SavePortraitImage(0);
                g_clientExoApp->GetParty()->heroEquipmentChanged = 0;
            }
            heroSelected = 0;
            if (system != 0 && creature != 0 && creature->CGameObject_data.Get() == system->selectedChar.Get())
                heroSelected = 1;
        }
        if (system != 0)
        {
            (*view->GetValueAddress())->SetCreatureId(system->selectedChar.Get());
            view->NotifyObservers();
        }
    }
    return true;
}

// FUNCTION: 0x00731B10
bool GUI::GUIInventory::HandleMessage_SetItemListFilterMessage(const SetItemListFilterMessage &message)
{
    if (backpackView.Get() != 0)
    {
        (*backpackView.GetValueAddress())->SetFilterByKey(message.filterKey);
        backpackView.NotifyObservers();
    }
    if (EclipseGame::Get() != 0 && activeFilterKey != message.filterKey)
        activeFilterKey = message.filterKey;
    return true;
}

// FUNCTION: 0x00731B70
bool GUI::GUIInventory::HandleMessage_ClearNewlyAcquiredFlagMessage(const ClearNewlyAcquiredFlagMessage &message)
{
    CCItem *item = g_clientExoApp->GetItemById(message.itemId);
    if (item != 0)
    {
        item->newlyAcquired.Set(false);
        unsigned int group = item->stackingGroupId.Get();
        Inventory *inventory = g_clientExoApp->GetParty()->inventory;
        ItemLocation *location = item->location;
        if (location == inventory->backpack.Get())
        {
            ItemIteratorHandle it(inventory->backpack.Get());
            while (IteratorValid(it))
            {
                if (IteratorCurrent(it)->stackingGroupId.Get() == group)
                    IteratorCurrent(it)->newlyAcquired.Set(false);
                IteratorNext(it);
            }
        }
        else
        {
            if (location != inventory->plotItems.Get())
                return true;
            ItemIteratorHandle it(inventory->plotItems.Get());
            while (IteratorValid(it))
            {
                if (IteratorCurrent(it)->stackingGroupId.Get() == group)
                    IteratorCurrent(it)->newlyAcquired.Set(false);
                IteratorNext(it);
            }
        }
    }
    return true;
}

// FUNCTION: 0x00731D60
bool GUI::GUIInventory::HandleMessage_SetBackpackSortMessage(const SetBackpackSortMessage &message)
{
    if (backpackView.Get() != 0)
    {
        CCParty *party = g_clientExoApp->GetParty();
        if (party != 0)
        {
            party->SetBackpackSort(message.sortMode);
            (*backpackView.GetValueAddress())->Refresh(0);
            backpackView.NotifyObservers();
        }
    }
    return true;
}

// The backpack handler calls the forced-refresh body: both refresh the backpack
// view (one function in the exe).
template <> inline PartyBackpackChangedHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIInventory::HandleMessage_ForceInventoryRefreshMessage);
}

template <> inline PartyPlotItemsChangedHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIInventory::HandleMessage_PartyPlotItemsChangedMessage);
}

template <> inline ContainerChangedHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIInventory::HandleMessage_ContainerChangedMessage);
}

template <> inline SelectedGUICharacterChangedHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIInventory::HandleMessage_SelectedGUICharacterChangedMessage);
}

template <> inline SetItemListFilterHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIInventory::HandleMessage_SetItemListFilterMessage);
}

template <> inline ForceInventoryRefreshHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIInventory::HandleMessage_ForceInventoryRefreshMessage);
}

template <> inline ClearNewlyAcquiredFlagHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIInventory::HandleMessage_ClearNewlyAcquiredFlagMessage);
}

template <> inline SetBackpackSortHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIInventory::HandleMessage_SetBackpackSortMessage);
}

// FUNCTION: 0x00731DB0
void GUI::GUIInventory::RegisterHandler_PartyBackpackChangedMessage()
{
    PartyBackpackChangedHandler *h = new PartyBackpackChangedHandler;
    if ((PartyBackpackChangedMessage::GetType::s_guard & 1) == 0)
    {
        PartyBackpackChangedMessage::GetType::s_guard |= 1;
        PartyBackpackChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &PartyBackpackChangedMessage::s_classInfo, h);
}

// FUNCTION: 0x00731E30
void GUI::GUIInventory::RegisterHandler_PartyPlotItemsChangedMessage()
{
    PartyPlotItemsChangedHandler *h = new PartyPlotItemsChangedHandler;
    if ((PartyPlotItemsChangedMessage::GetType::s_guard & 1) == 0)
    {
        PartyPlotItemsChangedMessage::GetType::s_guard |= 1;
        PartyPlotItemsChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &PartyPlotItemsChangedMessage::s_classInfo, h);
}

// FUNCTION: 0x00731EB0
void GUI::GUIInventory::RegisterHandler_ContainerChangedMessage()
{
    ContainerChangedHandler *h = new ContainerChangedHandler;
    if ((ContainerChangedMessage::GetType::s_guard & 1) == 0)
    {
        ContainerChangedMessage::GetType::s_guard |= 1;
        ContainerChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &ContainerChangedMessage::s_classInfo, h);
}

// FUNCTION: 0x00731F30
void GUI::GUIInventory::RegisterHandler_SelectedGUICharacterChangedMessage()
{
    SelectedGUICharacterChangedHandler *h = new SelectedGUICharacterChangedHandler;
    if ((SelectedGUICharacterChangedMessage::GetType::s_guard & 1) == 0)
    {
        SelectedGUICharacterChangedMessage::GetType::s_guard |= 1;
        SelectedGUICharacterChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &SelectedGUICharacterChangedMessage::s_classInfo, h);
}

// FUNCTION: 0x00731FB0
void GUI::GUIInventory::RegisterHandler_SetItemListFilterMessage()
{
    SetItemListFilterHandler *h = new SetItemListFilterHandler;
    if ((SetItemListFilterMessage::GetType::s_guard & 1) == 0)
    {
        SetItemListFilterMessage::GetType::s_guard |= 1;
        SetItemListFilterMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &SetItemListFilterMessage::s_classInfo, h);
}

// FUNCTION: 0x00732030
void GUI::GUIInventory::RegisterHandler_ForceInventoryRefreshMessage()
{
    ForceInventoryRefreshHandler *h = new ForceInventoryRefreshHandler;
    ((ForceInventoryRefreshMessage *)0)->ForceInventoryRefreshMessage::GetType();
    MessageRegistry *reg = (MessageRegistry *)this;
    reg->Register(GUIInventory::StaticClassInfo(), &ForceInventoryRefreshMessage::s_classInfo, h);
}

// FUNCTION: 0x007320B0
void GUI::GUIInventory::RegisterHandler_ClearNewlyAcquiredFlagMessage()
{
    ClearNewlyAcquiredFlagHandler *h = new ClearNewlyAcquiredFlagHandler;
    if ((ClearNewlyAcquiredFlagMessage::GetType::s_guard & 1) == 0)
    {
        ClearNewlyAcquiredFlagMessage::GetType::s_guard |= 1;
        ClearNewlyAcquiredFlagMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &ClearNewlyAcquiredFlagMessage::s_classInfo, h);
}

// FUNCTION: 0x00732130
void GUI::GUIInventory::RegisterHandler_SetBackpackSortMessage()
{
    SetBackpackSortHandler *h = new SetBackpackSortHandler;
    if ((SetBackpackSortMessage::GetType::s_guard & 1) == 0)
    {
        SetBackpackSortMessage::GetType::s_guard |= 1;
        SetBackpackSortMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    AsRegistry(this)->Register(&s_classInfo, &SetBackpackSortMessage::s_classInfo, h);
}

// FUNCTION: 0x007321D0
void GUI::GUIInventory::RegisterMessageHandlers()
{
    GUIInventory *self = (GUIInventory *)MessageRegistry::Get();
    self->RegisterHandler_PartyBackpackChangedMessage();
    self = (GUIInventory *)MessageRegistry::Get();
    self->RegisterHandler_PartyPlotItemsChangedMessage();
    self = (GUIInventory *)MessageRegistry::Get();
    self->RegisterHandler_ContainerChangedMessage();
    self = (GUIInventory *)MessageRegistry::Get();
    self->RegisterHandler_SelectedGUICharacterChangedMessage();
    self = (GUIInventory *)MessageRegistry::Get();
    self->RegisterHandler_SetItemListFilterMessage();
    self = (GUIInventory *)MessageRegistry::Get();
    self->RegisterHandler_ForceInventoryRefreshMessage();
    self = (GUIInventory *)MessageRegistry::Get();
    self->RegisterHandler_ClearNewlyAcquiredFlagMessage();
    self = (GUIInventory *)MessageRegistry::Get();
    self->RegisterHandler_SetBackpackSortMessage();
}

// The base declaration returns int. The executable returns without setting a
// result.
// FUNCTION: 0x00732230
void GUI::GUIInventory::RegisterClass()
{
    StaticClassInfo();
    if (s_classInfo.id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
            SmartData::SmartObject::RegisterClass();
        GUIInventory::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x00732280 MessageFactoryRegistry::RegisterText<PartyBackpackChangedMessage>
// FUNCTION: 0x00732340 MessageFactoryRegistry::RegisterText<PartyPlotItemsChangedMessage>
// FUNCTION: 0x00732400 MessageFactoryRegistry::RegisterText<ContainerChangedMessage>
// FUNCTION: 0x007324C0 MessageFactoryRegistry::RegisterText<SelectedGUICharacterChangedMessage>
// FUNCTION: 0x00732580 MessageFactoryRegistry::RegisterText<SetItemListFilterMessage>
// FUNCTION: 0x00732640 MessageFactoryRegistry::RegisterText<ClearNewlyAcquiredFlagMessage>
// FUNCTION: 0x00732700 MessageFactoryRegistry::RegisterText<SetBackpackSortMessage>

// FUNCTION: 0x007327C0
GUI::GUIInventory::GUIInventory(const GUIInventory &other)
    : GUIScene(other), paperdoll(other.paperdoll), n0C4(other.n0C4), n110(other.n110), n15C(other.n15C),
      n1A8(other.n1A8), activeFilterKey(other.activeFilterKey), heroSelected(other.heroSelected),
      backpackView(other.backpackView), plotItems(other.plotItems), containerView(other.containerView),
      isContainer(other.isContainer), containerHasPlotItems(other.containerHasPlotItems),
      canAddItemsToContainer(other.canAddItemsToContainer)
{
}

// FUNCTION: 0x00732970
SmartData::SmartObject *GUI::GUIInventory::Clone()
{
    return new GUIInventory(*this);
}

// The notifiers' token path: the caller's temporary string, passed by address.
static __forceinline void *TokenPathArg(const ECBase::ECString &path)
{
    return (void *)&path;
}

// FUNCTION: 0x007329E0
GUI::GUIInventory::GUIInventory()
    : GUIScene(L"Inventory", L"inventory", 3, 8, 0), paperdoll(0),
      n0C4(TokenPathArg(L"Party.Backpack"), new PartyBackpackChangedMessage, this),
      n110(TokenPathArg(L"Party.PlotItems"), new PartyPlotItemsChangedMessage, this),
      n15C(TokenPathArg(L"Container.Inventory"), new ContainerChangedMessage, this),
      n1A8(TokenPathArg(L"GUI.SelectedChar"), new SelectedGUICharacterChangedMessage, this), activeFilterKey(0),
      backpackView(0), plotItems(0), containerView(0), isContainer(false), containerHasPlotItems(false),
      canAddItemsToContainer(false)
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIInventory", this);
    AddNamedMember(L"PartyBackpackView", &backpackView);
    AddNamedMember(L"PartyPlotItemsView", &plotItems);
    AddNamedMember(L"ContainerView", &containerView);
    AddNamedMember(L"ShowContainer", &isContainer);
    AddNamedMember(L"ContainerHasPlotItems", &containerHasPlotItems);
    AddNamedMember(L"CanAddItemsToContainer", &canAddItemsToContainer);
    MessageFactoryRegistry::Get()->RegisterText<PartyBackpackChangedMessage>(L"PartyBackpackChangedMessage");
    MessageFactoryRegistry::Get()->RegisterText<PartyPlotItemsChangedMessage>(L"PartyPlotItemsChangedMessage");
    MessageFactoryRegistry::Get()->RegisterText<ContainerChangedMessage>(L"ContainerChangedMessage");
    MessageFactoryRegistry::Get()->RegisterText<SelectedGUICharacterChangedMessage>(
        L"SelectedGUICharacterChangedMessage");
    MessageFactoryRegistry::Get()->RegisterText<SetItemListFilterMessage>(L"SetItemListFilterMessage");
    MessageFactoryRegistry::Get()->RegisterText<ClearNewlyAcquiredFlagMessage>(L"ClearNewlyAcquiredFlagMessage");
    MessageFactoryRegistry::Get()->RegisterText<SetBackpackSortMessage>(L"SetBackpackSortMessage");
    heroSelected = 0;
}
