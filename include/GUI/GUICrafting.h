#pragma once
#include "NoWinClassMacros.h"
// GUI::GUICrafting. Drafted by tools/gen_headers.py from the matched files; offsets checked below.
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "GUI/GUIScene.h"
#include <stddef.h>
class CountIngredientsMessage; class CraftItemMessage;
namespace Messages { class ClassInfo; }
class CountIngredientsMessage;
class CraftItemMessage;

namespace GUI {
class GUICrafting : public GUI::GUIScene {
public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo* (*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo* GetClassInfo();  // override slot 0, 0x00727540
    virtual SmartData::SmartObject* Clone();  // override slot 1, 0x00727C10
    virtual int RegisterClass();  // override slot 2, 0x00727570
    virtual void RegisterMessageHandlers();  // override slot 3, 0x00726660
    virtual ~GUICrafting();  // override slot 4, 0x00727C80
    virtual void OnShow();  // override slot 5, 0x007276E0
    virtual void Close();  // override slot 6, 0x00727BF0
    GUICrafting(const GUICrafting& src);  // 0x00727640
    GUICrafting();  // 0x00727E20
    bool HandleMessage_CountIngredientsMessage(const ::CountIngredientsMessage& message);  // 0x007262D0
    bool HandleMessage_CraftItemMessage(const ::CraftItemMessage& message);  // 0x00726430
    void RegisterHandler_CraftItemMessage();  // 0x007265E0
    void RegisterHandler_CountIngredientsMessage();  // 0x00726560

    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> GUICrafting_data;  // +0xC0
    SmartData::Attribute<void*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0xD0;  // +0xD0

    char pad_00E0[0xC];  // +0xE0 to the end, nothing proves a field

    // Overloads the handler templates are named by (Messages/Private/MemberFunctionMessageHandler.h); the
    // registrations in the sources use the library-named HandleMessage_<Message> members.
public:
    bool HandleMessage(const ::CountIngredientsMessage& message);
    bool HandleMessage(const ::CraftItemMessage& message);
};
}
typedef char GUI__GUICrafting_off_GUICrafting_data[offsetof(GUI::GUICrafting, GUICrafting_data) == 0xC0 ? 1 : -1];
typedef char GUI__GUICrafting_off_field_0xD0[offsetof(GUI::GUICrafting, field_0xD0) == 0xD0 ? 1 : -1];
typedef char GUICrafting_size_check[sizeof(GUI::GUICrafting) == 0xEC ? 1 : -1];
