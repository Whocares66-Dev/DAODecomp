#pragma once
#include "NoWinClassMacros.h"
// GUI::GUIItemExamine. Drafted by tools/gen_headers.py from the matched files;
// offsets checked below. sizeof 0x108 (structs.csv / matched files), 0 virtual
// slots own, 5 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "ECBase/ECString.h"
#include "GUI/GUIScene.h"
#include <stddef.h>
namespace Messages
{
class ClassInfo;
}
class ShowItemExamineMessage;

namespace GUI
{
class GUIItemExamine : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo();                                        // override slot 0, 0x00720150
    virtual SmartData::SmartObject *Clone();                                            // override slot 1, 0x007202B0
    virtual void RegisterClass();                                                       // override slot 2, 0x00720350
    virtual void RegisterMessageHandlers();                                             // override slot 3, 0x00720340
    virtual ~GUIItemExamine();                                                          // override slot 4, 0x00720320
    GUIItemExamine(const GUIItemExamine &other);                                        // 0x00720180
    GUIItemExamine();                                                                   // 0x00720460
    bool HandleMessage_ShowItemExamineMessage(const ::ShowItemExamineMessage &message); // 0x00720010
    void RegisterHandler_ShowItemExamineMessage();                                      // 0x00720230

    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr0xC0; // +0xC0
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr0xE8; // +0xE8
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr0xF8; // +0xF8

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::ShowItemExamineMessage &message);
};
} // namespace GUI
typedef char GUI__GUIItemExamine_off_attr0xC0[offsetof(GUI::GUIItemExamine, attr0xC0) == 0xC0 ? 1 : -1];
typedef char GUI__GUIItemExamine_off_attr0xE8[offsetof(GUI::GUIItemExamine, attr0xE8) == 0xE8 ? 1 : -1];
typedef char GUI__GUIItemExamine_off_attr0xF8[offsetof(GUI::GUIItemExamine, attr0xF8) == 0xF8 ? 1 : -1];
typedef char GUI__GUIItemExamine_size[sizeof(GUI::GUIItemExamine) == 0x108 ? 1 : -1];
typedef char GUIItemExamine_size_check[sizeof(GUI::GUIItemExamine) == 0x108 ? 1 : -1];
