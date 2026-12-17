#pragma once
#include "NoWinClassMacros.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/TokenStringNotifier.h"
#include "GUI/GUIScene.h"
#include "Game/ScriptConstants.h"
#include "IGUISystem.h"
#include <stddef.h>
#include "FilteredGroupedItemView.h"

class ClearNewlyAcquiredFlagMessage;
class ContainerChangedMessage;
class PartyBackpackChangedMessage;
class PartyPlotItemsChangedMessage;
class SelectedGUICharacterChangedMessage;
class SetBackpackSortMessage;
class SetItemListFilterMessage;

namespace GUI
{
class ForceInventoryRefreshMessage;
class GUIPaperdoll;

class GUIInventory : public GUI::GUIScene
{
  public:
    static GUIInventory *FromSystem(IGUISystem &gui)
    {
        return static_cast<GUIInventory *>(gui.Scene(ScriptConst::GUI_INVENTORY));
    }

    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x00731250
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x00732970
    virtual void RegisterClass();                // override slot 2, 0x00732230
    virtual void RegisterMessageHandlers();      // override slot 3, 0x007321D0
    virtual ~GUIInventory();                     // override slot 4, 0x007321B0
    virtual void OnShow();                       // override slot 5, 0x00731280
    virtual void Close();                        // override slot 6, 0x007315E0
    GUIInventory();                              // 0x007329E0
    void UpdatePaperdoll(float dt);
    // Close and the equipment update test g_onlineFeatures.isLoggedIn (0x00C23A75 is that byte of the object)
    // (HandleMessage_SelectedGUICharacterChangedMessage
    // 0x00731A5E)

    GUIPaperdoll *paperdoll;                             // +0xC0
    SmartData::TokenStringNotifier backpackNotifier;     // +0xC4: token "Party.Backpack" (constructor 0x007329E0)
    SmartData::TokenStringNotifier plotItemsNotifier;    // +0x110: token "Party.PlotItems"
    SmartData::TokenStringNotifier containerNotifier;    // +0x15C: token "Container.Inventory"
    SmartData::TokenStringNotifier selectedCharNotifier; // +0x1A8: token "GUI.SelectedChar"
    int activeFilterKey;                                 // +0x1F4
    unsigned char heroSelected;                          // +0x1F8
    SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>
        backpackView; // +0x1FC (copy constructor 0x007327C0; OnShow 0x00731280
                      // Get/Set)
    SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup> plotItems;     // +0x20C
    SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup> containerView; // +0x21C
    SmartData::Attribute<bool> isContainer;                                                               // +0x22C
    SmartData::Attribute<bool> containerHasPlotItems;                                                     // +0x23C
    SmartData::Attribute<bool> canAddItemsToContainer;                                                    // +0x24C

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
