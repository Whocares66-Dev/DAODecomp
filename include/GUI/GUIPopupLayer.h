#pragma once
#include "NoWinClassMacros.h"
// GUI::GUIPopupLayer. Drafted by tools/gen_headers.py from the matched files;
// offsets checked below. sizeof 0x380 (structs.csv / matched files), 0 virtual
// slots own, 5 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObjectIDMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "ECBase/ECString.h"
#include "GUI/GUIScene.h"
#include <stddef.h>
class PopupData;
class IncomingMessage;
namespace Messages
{
class ClassInfo;
}
class ScriptDialogResultMessage;

namespace GUI
{
class GUIPopupLayer : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_GUARDED(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x00709610
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x00709A80
    virtual void RegisterClass();                // override slot 2, 0x00709B20
    virtual void RegisterMessageHandlers();      // override slot 3, 0x00709B10
    virtual ~GUIPopupLayer();                    // override slot 4, 0x00709AF0
    GUIPopupLayer(const GUIPopupLayer &other);   // 0x00709670
    GUIPopupLayer();                             // 0x00709C30
    void ResetPopup();                           // 0x00708C70
    void SetPopupData(PopupData *popupData);          // 0x00709280

    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a0c0; // +0xC0
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a0e8; // +0xE8
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a0f8; // +0xF8
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a108; // +0x108
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a130; // +0x130
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a140; // +0x140
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a150; // +0x150
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a178; // +0x178
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a1a0; // +0x1A0
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a1c8; // +0x1C8
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a1f0; // +0x1F0
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a200; // +0x200
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a210; // +0x210
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a238; // +0x238
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a260; // +0x260
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a288; // +0x288
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a2b0; // +0x2B0
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a2d8; // +0x2D8
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a300; // +0x300
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a328; // +0x328
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a350; // +0x350
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a360; // +0x360
    SmartData::Attribute<unsigned int, ObjectIDMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a370; // +0x370

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::ScriptDialogResultMessage &message);
};
} // namespace GUI
