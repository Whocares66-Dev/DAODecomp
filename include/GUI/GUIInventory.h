#pragma once
#include "NoWinClassMacros.h"
// GUI::GUIInventory. Drafted by tools/gen_headers.py from the matched files;
// offsets checked below.
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/TokenStringNotifier.h"
#include "GUI/GUIScene.h"
#include <stddef.h>
#include "FilteredGroupedItemView.h"
class BackpackSortMessage;
class ClearMsg;
class FilterMsg;
class FilteredGroupedItemView;
namespace GUI
{
class GUIPaperdoll;
}
namespace Messages
{
class ClassInfo;
}
class ClearNewlyAcquiredFlagMessage;
class ContainerChangedMessage;
namespace GUI
{
class ForceInventoryRefreshMessage;
}
class PartyBackpackChangedMessage;
class PartyPlotItemsChangedMessage;
class SelectedGUICharacterChangedMessage;
class SetBackpackSortMessage;
class SetItemListFilterMessage;

namespace GUI
{
class GUIInventory : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x00731250
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x00732970
    virtual void RegisterClass();                // override slot 2, 0x00732230
    virtual void RegisterMessageHandlers();      // override slot 3, 0x007321D0
    virtual ~GUIInventory();                     // override slot 4, 0x007321B0
    virtual void OnShow();                       // override slot 5, 0x00731280
    virtual void Close();                        // override slot 6, 0x007315E0
    GUIInventory(const GUIInventory &other);     // 0x007327C0
    GUIInventory();                              // 0x007329E0
    bool HandleMessage_ClearNewlyAcquiredFlagMessage(const ::ClearNewlyAcquiredFlagMessage &message);    // 0x00731B70
    bool HandleMessage_ContainerChangedMessage(const ::ContainerChangedMessage &message);                // 0x007319A0
    bool HandleMessage_ForceInventoryRefreshMessage(const ::GUI::ForceInventoryRefreshMessage &message); // 0x00731920
    bool HandleMessage_PartyPlotItemsChangedMessage(const ::PartyPlotItemsChangedMessage &message);      // 0x00731960
    bool HandleMessage_SelectedGUICharacterChangedMessage(
        const ::SelectedGUICharacterChangedMessage &message);                               // 0x007319E0
    bool HandleMessage_SetBackpackSortMessage(const ::SetBackpackSortMessage &message);     // 0x00731D60
    bool HandleMessage_SetItemListFilterMessage(const ::SetItemListFilterMessage &message); // 0x00731B10
    void RegisterHandler_ClearNewlyAcquiredFlagMessage();                                   // 0x007320B0
    void RegisterHandler_ContainerChangedMessage();                                         // 0x00731EB0
    void RegisterHandler_ForceInventoryRefreshMessage();                                    // 0x00732030
    void RegisterHandler_PartyBackpackChangedMessage();                                     // 0x00731DB0
    void RegisterHandler_PartyPlotItemsChangedMessage();                                    // 0x00731E30
    void RegisterHandler_SelectedGUICharacterChangedMessage();                              // 0x00731F30
    void RegisterHandler_SetBackpackSortMessage();                                          // 0x00732130
    void RegisterHandler_SetItemListFilterMessage();                                        // 0x00731FB0
    // Close and the equipment update test g_onlineFeatures.isLoggedIn (0x00C23A75 is that byte of the object)
    // (HandleMessage_SelectedGUICharacterChangedMessage
    // 0x00731A5E)

    GUIPaperdoll *paperdoll;             // +0xC0
    SmartData::TokenStringNotifier n0C4; // +0xC4
    SmartData::TokenStringNotifier n110; // +0x110
    SmartData::TokenStringNotifier n15C; // +0x15C
    SmartData::TokenStringNotifier n1A8; // +0x1A8
    int activeFilterKey;                 // +0x1F4
    unsigned char heroSelected;          // +0x1F8
    char pad_01F9[0x3];                  // +0x1F9 nothing proves a field here
    SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        backpackView; // +0x1FC (copy constructor 0x007327C0; OnShow 0x00731280
                      // Get/Set)
    SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        plotItems; // +0x20C
    SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        containerView; // +0x21C
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        isContainer; // +0x22C
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        containerHasPlotItems; // +0x23C
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        canAddItemsToContainer; // +0x24C

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::ClearNewlyAcquiredFlagMessage &message);
    bool HandleMessage(const ::ContainerChangedMessage &message);
    bool HandleMessage(const ::GUI::ForceInventoryRefreshMessage &message);
    bool HandleMessage(const ::PartyBackpackChangedMessage &message);
    bool HandleMessage(const ::PartyPlotItemsChangedMessage &message);
    bool HandleMessage(const ::SelectedGUICharacterChangedMessage &message);
    bool HandleMessage(const ::SetBackpackSortMessage &message);
    bool HandleMessage(const ::SetItemListFilterMessage &message);
};
} // namespace GUI
typedef char GUI__GUIInventory_off_paperdoll[offsetof(GUI::GUIInventory, paperdoll) == 0xC0 ? 1 : -1];
typedef char GUI__GUIInventory_off_n0C4[offsetof(GUI::GUIInventory, n0C4) == 0xC4 ? 1 : -1];
typedef char GUI__GUIInventory_off_n110[offsetof(GUI::GUIInventory, n110) == 0x110 ? 1 : -1];
typedef char GUI__GUIInventory_off_n15C[offsetof(GUI::GUIInventory, n15C) == 0x15C ? 1 : -1];
typedef char GUI__GUIInventory_off_n1A8[offsetof(GUI::GUIInventory, n1A8) == 0x1A8 ? 1 : -1];
typedef char GUI__GUIInventory_off_activeFilterKey[offsetof(GUI::GUIInventory, activeFilterKey) == 0x1F4 ? 1 : -1];
typedef char GUI__GUIInventory_off_heroSelected[offsetof(GUI::GUIInventory, heroSelected) == 0x1F8 ? 1 : -1];
typedef char GUI__GUIInventory_off_backpackView[offsetof(GUI::GUIInventory, backpackView) == 0x1FC ? 1 : -1];
typedef char GUI__GUIInventory_off_plotItems[offsetof(GUI::GUIInventory, plotItems) == 0x20C ? 1 : -1];
typedef char GUI__GUIInventory_off_containerView[offsetof(GUI::GUIInventory, containerView) == 0x21C ? 1 : -1];
typedef char GUI__GUIInventory_off_isContainer[offsetof(GUI::GUIInventory, isContainer) == 0x22C ? 1 : -1];
typedef char
    GUI__GUIInventory_off_containerHasPlotItems[offsetof(GUI::GUIInventory, containerHasPlotItems) == 0x23C ? 1 : -1];
typedef char
    GUI__GUIInventory_off_canAddItemsToContainer[offsetof(GUI::GUIInventory, canAddItemsToContainer) == 0x24C ? 1 : -1];
typedef char GUIInventory_size_check[sizeof(GUI::GUIInventory) == 0x25C ? 1 : -1];
