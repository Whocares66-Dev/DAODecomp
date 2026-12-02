// The original translation unit of the object 0x007310F0..0x00733930 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/GUIInventory.h"
#include "GUI/GUIScene.h"
#include "GUI/GUIPaperdoll.h"
#include "GUI/ForceInventoryRefreshMessage.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/ScaleformManager.h"
#include "Backpack.h"
#include "CCCreature.h"
#include "CCItem.h"
#include "CCParty.h"
#include "CCPlaceable.h"
#include "CClientExoApp.h"
#include "EclipseGame.h"
#include "Equipment.h"
#include "ItemMove.h"
#include "FilteredGroupedItemView.h"
#include "Inventory.h"
#include "ItemIteratorHandle.h"
#include "PlotItems.h"
#include "PortraitRenderer.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#undef GetObject
#include "SmartData/TokenManager.h"
#include "ECBase/ECString.h"
#include "PartyBackpackChangedMessage.h"
#include "PartyPlotItemsChangedMessage.h"
#include "ContainerChangedMessage.h"
#include "SelectedGUICharacterChangedMessage.h"
#include "SetItemListFilterMessage.h"
#include "ClearNewlyAcquiredFlagMessage.h"
#include "SetBackpackSortMessage.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

Messages::ClassInfo GUI::GUIInventory::s_classInfo = {-1, 0};

template <> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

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

template <> inline __declspec(noinline) FilteredGroupedItemView **ItemViewAttribute::GetValueAddress()
{
    return &value;
}

template <> inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() throw()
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
        return reinterpret_cast<ItemIteratorImpl *>(it.handle)->IsValidBool();
    return false;
}

static __forceinline CCItem *IteratorCurrent(const ItemIteratorHandle &it)
{
    return it.handle ? reinterpret_cast<ItemIteratorImpl *>(it.handle)->Current() : 0;
}

static __forceinline void IteratorNext(const ItemIteratorHandle &it)
{
    if (it.handle)
        reinterpret_cast<ItemIteratorImpl *>(it.handle)->Next();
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

// The backpack handler calls the forced-refresh body: both refresh the backpack
// view (one function in the exe).
template <> inline PartyBackpackChangedHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIInventory::*Callback)(const GUI::ForceInventoryRefreshMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIInventory::HandleMessage_ForceInventoryRefreshMessage;
}

template <> inline PartyPlotItemsChangedHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIInventory::*Callback)(const PartyPlotItemsChangedMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIInventory::HandleMessage_PartyPlotItemsChangedMessage;
}

template <> inline ContainerChangedHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIInventory::*Callback)(const ContainerChangedMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIInventory::HandleMessage_ContainerChangedMessage;
}

template <> inline SelectedGUICharacterChangedHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIInventory::*Callback)(const SelectedGUICharacterChangedMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIInventory::HandleMessage_SelectedGUICharacterChangedMessage;
}

template <> inline SetItemListFilterHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIInventory::*Callback)(const SetItemListFilterMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIInventory::HandleMessage_SetItemListFilterMessage;
}

template <> inline ForceInventoryRefreshHandler::MemberFunctionMessageHandler()
{
}

template <> inline ClearNewlyAcquiredFlagHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIInventory::*Callback)(const ClearNewlyAcquiredFlagMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIInventory::HandleMessage_ClearNewlyAcquiredFlagMessage;
}

template <> inline SetBackpackSortHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIInventory::*Callback)(const SetBackpackSortMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIInventory::HandleMessage_SetBackpackSortMessage;
}

inline void *GUI::ForceInventoryRefreshMessage::GetType()
{
    static unsigned s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard |= 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

#include "GUI/GUIMain.h"
#pragma warning(disable : 4716) // RegisterClass has an int signature and no
                                // result on the fall-through path.

namespace GUI
{
Messages::ClassInfo GUIMain::s_classInfo = {-1, 0};

float GUIMain::s_defaultMinimapDistance = 36.0f;

} // namespace GUI

#include "GUI/GUICutscene.h"

namespace GUI
{
Messages::ClassInfo GUICutscene::s_classInfo = {-1, 0};

}

#include "GUI/GUIConversation.h"
#include "GUI/GUISystem.h"

Messages::ClassInfo GUI::GUIConversation::s_classInfo = {-1, 0};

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
    if (!attr22C.Get())
    {
        paperdoll = new GUIPaperdoll(0x10e, 0x1cb);
        paperdoll->RegisterTokens();
        paperdoll->RefreshTokens();
        paperdoll->RegisterClass();
    }
    if (attr1FC.Get() == 0)
    {
        FilteredGroupedItemView *view = new FilteredGroupedItemView(GetBackpack(g_clientExoApp->GetParty()->inventory));
        attr1FC.Set(view);
        n0C4.Refresh();
    }
    ItemViewAttribute *plotItemsView = &attr20C;
    if (plotItemsView->Get() == 0)
    {
        FilteredGroupedItemView *view =
            new FilteredGroupedItemView(GetPlotItems(g_clientExoApp->GetParty()->inventory));
        plotItemsView->Set(view);
        n110.Refresh();
    }
    attr23C.Set(false);
    if (attr22C.Get())
    {
        ItemViewAttribute *view = &attr21C;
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
                    attr23C.Set(true);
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

// FUNCTION: 0x007315E0
void GUI::GUIInventory::Close()
{
    if (paperdoll != 0 && g_clientExoApp->GetParty() != 0 && s_portraitRefreshEnabled)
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
    FilteredGroupedItemView *o1 = attr1FC.Get();
    if (o1 != 0)
        delete o1;
    attr1FC.Set(0);
    n110.StopObservingAll();
    FilteredGroupedItemView *o2 = attr20C.Get();
    if (o2 != 0)
        delete o2;
    attr20C.Set(0);
    n15C.StopObservingAll();
    FilteredGroupedItemView *o3 = attr21C.Get();
    if (o3 != 0)
        delete o3;
    attr21C.Set(0);
    n1A8.StopObservingAll();

    if (g_clientExoApp->GetParty() != 0)
    {
        CCParty *party = g_clientExoApp->GetParty();
        ECBase::ECDynArray<unsigned int> *ids = &party->activePartyIds;
        unsigned int i = 0;
        if (party->activePartyIds.size() > 0)
        {
            do
            {
                CCCreature *c = g_clientExoApp->GetCreatureById((*ids)[i]);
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
                ++i;
            } while (i < party->activePartyIds.size());
        }
    }
    attr22C.Set(false);
    field1F4 = 0;
    ClearTokenObject(L"Container");
}

// FUNCTION: 0x00731920
bool GUI::GUIInventory::HandleMessage_ForceInventoryRefreshMessage(const ForceInventoryRefreshMessage &)
{
    if (attr1FC.Get() != 0)
    {
        (*attr1FC.GetValueAddress())->Refresh(0);
        attr1FC.NotifyObservers();
    }
    return true;
}

// FUNCTION: 0x00731960
bool GUI::GUIInventory::HandleMessage_PartyPlotItemsChangedMessage(const PartyPlotItemsChangedMessage &)
{
    if (attr20C.Get() != 0)
    {
        (*attr20C.GetValueAddress())->Refresh(0);
        attr20C.NotifyObservers();
    }
    return true;
}

// FUNCTION: 0x007319A0
bool GUI::GUIInventory::HandleMessage_ContainerChangedMessage(const ContainerChangedMessage &)
{
    if (attr21C.Get() != 0)
    {
        (*attr21C.GetValueAddress())->Refresh(0);
        attr21C.NotifyObservers();
    }
    return true;
}

// FUNCTION: 0x007319E0
bool GUI::GUIInventory::HandleMessage_SelectedGUICharacterChangedMessage(const SelectedGUICharacterChangedMessage &)
{
    ItemViewAttribute *view = &attr1FC;
    if (view->Get() != 0)
    {
        DragonAgeGUISystem *system = static_cast<DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
        if (g_clientExoApp->GetParty() != 0)
        {
            CCCreature *creature = GetHeroCreature(g_clientExoApp);
            if (paperdoll != 0 && unk1F8 != 0 && g_clientExoApp->GetParty()->heroEquipmentChanged != 0 &&
                s_portraitRefreshEnabled)
            {
                paperdoll->UpdateCharacterPortrait();
                if (creature != 0 && creature->portraitRenderer != 0)
                    creature->portraitRenderer->SavePortraitImage(0);
                g_clientExoApp->GetParty()->heroEquipmentChanged = 0;
            }
            unk1F8 = 0;
            if (system != 0 && creature != 0 && creature->CGameObject_data.Get() == system->selectedChar.Get())
                unk1F8 = 1;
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
    if (attr1FC.Get() != 0)
    {
        (*attr1FC.GetValueAddress())->SetFilterByKey(message.unk4);
        attr1FC.NotifyObservers();
    }
    if (EclipseGame::Get() != 0 && field1F4 != message.unk4)
        field1F4 = message.unk4;
    return true;
}

// FUNCTION: 0x00731B70
bool GUI::GUIInventory::HandleMessage_ClearNewlyAcquiredFlagMessage(const ClearNewlyAcquiredFlagMessage &message)
{
    CCItem *item = g_clientExoApp->GetItemById(message.field4);
    if (item != 0)
    {
        item->newlyAcquired.Set(false);
        unsigned int group = item->stackingGroupId.Get();
        Inventory *inventory = g_clientExoApp->GetParty()->inventory;
        ItemLocation *location = item->location;
        if (location == inventory->backpack.Get())
        {
            ItemIteratorHandle it(reinterpret_cast<ItemLocation *>(inventory->backpack.Get()));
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
            ItemIteratorHandle it(reinterpret_cast<ItemLocation *>(inventory->plotItems.Get()));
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
    if (attr1FC.Get() != 0)
    {
        CCParty *party = g_clientExoApp->GetParty();
        if (party != 0)
        {
            party->SetBackpackSort(message.unk4);
            (*attr1FC.GetValueAddress())->Refresh(0);
            attr1FC.NotifyObservers();
        }
    }
    return true;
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
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&PartyBackpackChangedMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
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
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&PartyPlotItemsChangedMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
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
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&ContainerChangedMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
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
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&SelectedGUICharacterChangedMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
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
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&SetItemListFilterMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x00732030
void GUI::GUIInventory::RegisterHandler_ForceInventoryRefreshMessage()
{
    typedef bool (GUIInventory::*HandlerFn)(const ForceInventoryRefreshMessage &);
    ForceInventoryRefreshHandler *p = (ForceInventoryRefreshHandler *)::operator new(0x10);
    ForceInventoryRefreshHandler *h;
    if (p != 0)
    {
        HandlerFn fn = &GUIInventory::HandleMessage_ForceInventoryRefreshMessage;
        p->ForceInventoryRefreshHandler::MemberFunctionMessageHandler();
        *reinterpret_cast<HandlerFn *>(&p->handlerFn) = fn;
        h = p;
    }
    else
    {
        h = 0;
    }
    ((ForceInventoryRefreshMessage *)0)->ForceInventoryRefreshMessage::GetType();
    MessageRegistry *reg = (MessageRegistry *)this;
    reg->Register((unsigned int *)GUIInventory::StaticClassInfo(),
                  (unsigned int *)&ForceInventoryRefreshMessage::s_classInfo, (unsigned int)h);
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
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&ClearNewlyAcquiredFlagMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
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
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(&s_classInfo),
        reinterpret_cast<unsigned int *>(&SetBackpackSortMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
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
#pragma warning(push)

// FUNCTION: 0x00732230
int GUI::GUIInventory::RegisterClass()
{
    StaticClassInfo();
    if (s_classInfo.id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
            SmartData::SmartObject::RegisterClass();
        GUIInventory::RegisterMessageHandlers();
    }
}

#pragma warning(pop)

// FUNCTION: 0x007327C0
GUI::GUIInventory::GUIInventory(const GUIInventory &other)
    : GUIScene(other), paperdoll(other.paperdoll), n0C4(other.n0C4), n110(other.n110), n15C(other.n15C),
      n1A8(other.n1A8), field1F4(other.field1F4), unk1F8(other.unk1F8), attr1FC(other.attr1FC), attr20C(other.attr20C),
      attr21C(other.attr21C), attr22C(other.attr22C), attr23C(other.attr23C), attr24C(other.attr24C)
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
      n1A8(TokenPathArg(L"GUI.SelectedChar"), new SelectedGUICharacterChangedMessage, this), field1F4(0), attr1FC(0),
      attr20C(0), attr21C(0), attr22C(false), attr23C(false), attr24C(false)
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIInventory", this);
    AddNamedMember(L"PartyBackpackView", &attr1FC);
    AddNamedMember(L"PartyPlotItemsView", &attr20C);
    AddNamedMember(L"ContainerView", &attr21C);
    AddNamedMember(L"ShowContainer", &attr22C);
    AddNamedMember(L"ContainerHasPlotItems", &attr23C);
    AddNamedMember(L"CanAddItemsToContainer", &attr24C);
    MessageFactoryRegistry::Get()->RegisterText<PartyBackpackChangedMessage>(L"PartyBackpackChangedMessage");
    MessageFactoryRegistry::Get()->RegisterText<PartyPlotItemsChangedMessage>(L"PartyPlotItemsChangedMessage");
    MessageFactoryRegistry::Get()->RegisterText<ContainerChangedMessage>(L"ContainerChangedMessage");
    MessageFactoryRegistry::Get()->RegisterText<SelectedGUICharacterChangedMessage>(
        L"SelectedGUICharacterChangedMessage");
    MessageFactoryRegistry::Get()->RegisterText<SetItemListFilterMessage>(L"SetItemListFilterMessage");
    MessageFactoryRegistry::Get()->RegisterText<ClearNewlyAcquiredFlagMessage>(L"ClearNewlyAcquiredFlagMessage");
    MessageFactoryRegistry::Get()->RegisterText<SetBackpackSortMessage>(L"SetBackpackSortMessage");
    unk1F8 = 0;
}

bool GUI::GUIInventory::s_portraitRefreshEnabled;

namespace GUI
{
// FUNCTION: 0x00733150
GUIMain::~GUIMain()
{
}

// FUNCTION: 0x00733200
Messages::ClassInfo *GUIMain::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00733230
int GUIMain::RegisterClass()
{
    if (StaticClassInfo()->id == -1 && static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
    }
}

// FUNCTION: 0x00733270
SmartData::SmartObject *GUIMain::Clone()
{
    return new GUIMain(*this);
}

// FUNCTION: 0x00733320
GUIMain::GUIMain() : GUIScene(L"Main", L"MainUI", 1, 0, 0), GUIMain_data(s_defaultMinimapDistance)
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIMain", this);
    AddNamedMember(L"MinimapDistance", &GUIMain_data);
}

// FUNCTION: 0x007334C0
GUICutscene::GUICutscene() : GUIScene(L"Cutscene", L"Cutscene", 5, 0, 0)
{
}

// FUNCTION: 0x00733580
GUICutscene::~GUICutscene()
{
}

// FUNCTION: 0x007335D0
Messages::ClassInfo *GUICutscene::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00733620
int GUICutscene::RegisterClass()
{
    if (StaticClassInfo()->id == -1 && static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
    }
}

// FUNCTION: 0x00733660
SmartData::SmartObject *GUICutscene::Clone()
{
    return new GUICutscene(*this);
}

} // namespace GUI

// FUNCTION: 0x007336E0
GUI::GUIConversation::GUIConversation() : GUIScene(L"Conversation", L"conversation", 5, 0, 0)
{
}

// FUNCTION: 0x007337A0
GUI::GUIConversation::~GUIConversation()
{
}

// FUNCTION: 0x007337F0
Messages::ClassInfo *GUI::GUIConversation::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00733840
void GUI::GUIConversation::OnShow()
{
    GUISystem *guiSystem = system;
    guiSystem->CloseScreen(*filename.GetValueAddress());
    GUIScene::OnShow();
}

#pragma warning(disable : 4715 4716)

// FUNCTION: 0x00733870
int GUI::GUIConversation::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
            return SmartData::SmartObject::RegisterClass();
    }
}

// FUNCTION: 0x007338B0
SmartData::SmartObject *GUI::GUIConversation::Clone()
{
    return new GUIConversation(*this);
}
