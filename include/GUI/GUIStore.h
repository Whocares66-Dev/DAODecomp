#pragma once
#include "NoWinClassMacros.h"
// GUI::GUIStore, the store scene and its two item views.
// Clone (0x0072A250) allocates 0x178 bytes for GUIScene, two attributes and two notifiers.
#include "SmartData/Attribute.h"
#include "SmartData/TokenStringNotifier.h"
#include "GUI/GUIScene.h"
#include "FilteredGroupedItemView.h"

class PartyBackpackChangedMessage;
class SetBackpackSortMessage;
class SetItemListFilterMessage;
class StoreChangedMessage;

namespace GUI
{
class GUIStore : public GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo() // override slot 0, 0x00729650
    {
        return StaticClassInfo();
    }
    virtual SmartData::SmartObject *Clone(); // override slot 1, 0x0072A250
    virtual void RegisterClass();            // override slot 2, 0x0072A070
    virtual void RegisterMessageHandlers();  // override slot 3, 0x0072A040
    virtual ~GUIStore();                     // override slot 4, deleting destructor 0x00729D40, body
                                             // 0x00729570
    virtual void OnShow();                   // override slot 5, 0x007296B0
    virtual void Close();                    // override slot 6, 0x00729820
    GUIStore();                              // 0x00729D60
    GUIStore(const GUIStore &other);         // 0x0072A160

    typedef SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup> ItemViewAttribute;

    ItemViewAttribute backpackView;                  // +0xC0
    ItemViewAttribute storeView;                     // +0xD0
    SmartData::TokenStringNotifier backpackNotifier; // +0xE0
    SmartData::TokenStringNotifier storeNotifier;    // +0x12C

    bool HandleMessage(const ::PartyBackpackChangedMessage &message);
    bool HandleMessage(const ::SetBackpackSortMessage &message);
    bool HandleMessage(const ::SetItemListFilterMessage &message);
    bool HandleMessage(const ::StoreChangedMessage &message);
};
} // namespace GUI
