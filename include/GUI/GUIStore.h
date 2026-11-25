#pragma once
#include "NoWinClassMacros.h"
// GUI::GUIStore. Drafted by tools/gen_headers.py from the matched files; offsets checked below.
// sizeof 0x178 (structs.csv / matched files), 0 virtual slots own, 7 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/TokenStringNotifier.h"
#include "GUI/GUIScene.h"
#include <stddef.h>
namespace Messages { class ClassInfo; }
class PartyBackpackChangedMessage;
class SetBackpackSortMessage;
class SetItemListFilterMessage;
class StoreChangedMessage;

namespace GUI {
class GUIStore : public GUI::GUIScene {
public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo* (*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo* GetClassInfo();  // override slot 0, 0x00729650
    virtual SmartData::SmartObject* Clone();  // override slot 1, 0x0072A250
    virtual int RegisterClass();  // override slot 2, 0x0072A070
    virtual void RegisterMessageHandlers();  // override slot 3, 0x0072A040
    virtual ~GUIStore();  // override slot 4, 0x00729D40
    virtual void OnShow();  // override slot 5, 0x007296B0
    virtual void Close();  // override slot 6, 0x00729820
    GUIStore();  // 0x00729D60
    bool HandleMessage_PartyBackpackChangedMessage(const ::PartyBackpackChangedMessage& message);  // 0x00729980
    bool HandleMessage_SetBackpackSortMessage(const ::SetBackpackSortMessage& message);  // 0x00729A70
    bool HandleMessage_SetItemListFilterMessage(const ::SetItemListFilterMessage& message);  // 0x00729A00
    bool HandleMessage_StoreChangedMessage(const ::StoreChangedMessage& message);  // 0x007299C0
    void RegisterHandler_PartyBackpackChangedMessage();  // 0x00729B40
    void RegisterHandler_SetBackpackSortMessage();  // 0x00729CC0
    void RegisterHandler_SetItemListFilterMessage();  // 0x00729C40
    void RegisterHandler_StoreChangedMessage();  // 0x00729BC0

    char attr[4];  // +0xC0, type SmartData::Attribute not declarable here
    char attr_C4[4];  // +0xC4, type SmartData::Attribute not declarable here
    char pad_00C8[0x8];  // +0xC8 nothing proves a field here
    char attr2[16];  // +0xD0, type SmartData::Attribute not declarable here
    SmartData::TokenStringNotifier notif0;  // +0xE0
    SmartData::TokenStringNotifier notif1;  // +0x12C

    // Overloads the handler templates are named by (Messages/Private/MemberFunctionMessageHandler.h); the
    // registrations in the sources use the library-named HandleMessage_<Message> members.
public:
    bool HandleMessage(const ::PartyBackpackChangedMessage& message);
    bool HandleMessage(const ::SetBackpackSortMessage& message);
    bool HandleMessage(const ::SetItemListFilterMessage& message);
    bool HandleMessage(const ::StoreChangedMessage& message);
};
}
typedef char GUI__GUIStore_off_attr[offsetof(GUI::GUIStore, attr) == 0xC0 ? 1 : -1];
typedef char GUI__GUIStore_off_attr_C4[offsetof(GUI::GUIStore, attr_C4) == 0xC4 ? 1 : -1];
typedef char GUI__GUIStore_off_attr2[offsetof(GUI::GUIStore, attr2) == 0xD0 ? 1 : -1];
typedef char GUI__GUIStore_off_notif0[offsetof(GUI::GUIStore, notif0) == 0xE0 ? 1 : -1];
typedef char GUI__GUIStore_off_notif1[offsetof(GUI::GUIStore, notif1) == 0x12C ? 1 : -1];
// size check left out: sizeof(GUI::GUIStore) is 352 here, the exe has 0x178
typedef char GUIStore_size_check[sizeof(GUI::GUIStore) == 0x178 ? 1 : -1];
