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
class IncomingMessage;
namespace Messages {
class ClassInfo;
}
class ScriptDialogResultMessage;

namespace GUI {
class GUIPopupLayer : public GUI::GUIScene {
public:
  DAO_DECLARE_CLASS_INFO_MEMBER(
      static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
  virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x00709610
  virtual SmartData::SmartObject *Clone();     // override slot 1, 0x00709A80
  virtual int RegisterClass();                 // override slot 2, 0x00709B20
  virtual void RegisterMessageHandlers();      // override slot 3, 0x00709B10
  virtual ~GUIPopupLayer();                    // override slot 4, 0x00709AF0
  GUIPopupLayer(const GUIPopupLayer &other);   // 0x00709670
  GUIPopupLayer();                             // 0x00709C30
  bool HandleMessage_ScriptDialogResultMessage(
      const ::ScriptDialogResultMessage &message);  // 0x007098C0
  void RegisterHandler_ScriptDialogResultMessage(); // 0x00709A00
  void ResetPopup();                                // 0x00708C70
  void SetPopupData(void *popupData);               // 0x00709280

  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a0c0; // +0xC0
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a0e8; // +0xE8
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a0f8; // +0xF8
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a108; // +0x108
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a130; // +0x130
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a140; // +0x140
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a150; // +0x150
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a178; // +0x178
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a1a0; // +0x1A0
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a1c8; // +0x1C8
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a1f0; // +0x1F0
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a200; // +0x200
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a210; // +0x210
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a238; // +0x238
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a260; // +0x260
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a288; // +0x288
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a2b0; // +0x2B0
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a2d8; // +0x2D8
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a300; // +0x300
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a328; // +0x328
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a350; // +0x350
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a360; // +0x360
  SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a370; // +0x370

  // Overloads the handler templates are named by
  // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
  // sources use the library-named HandleMessage_<Message> members.
public:
  bool HandleMessage(const ::ScriptDialogResultMessage &message);
};
} // namespace GUI
typedef char GUI__GUIPopupLayer_off_a0c0
    [offsetof(GUI::GUIPopupLayer, a0c0) == 0xC0 ? 1 : -1];
typedef char GUI__GUIPopupLayer_off_a0e8
    [offsetof(GUI::GUIPopupLayer, a0e8) == 0xE8 ? 1 : -1];
typedef char GUI__GUIPopupLayer_off_a0f8
    [offsetof(GUI::GUIPopupLayer, a0f8) == 0xF8 ? 1 : -1];
typedef char GUI__GUIPopupLayer_off_a108
    [offsetof(GUI::GUIPopupLayer, a108) == 0x108 ? 1 : -1];
typedef char GUI__GUIPopupLayer_off_a130
    [offsetof(GUI::GUIPopupLayer, a130) == 0x130 ? 1 : -1];
typedef char GUI__GUIPopupLayer_off_a140
    [offsetof(GUI::GUIPopupLayer, a140) == 0x140 ? 1 : -1];
typedef char GUI__GUIPopupLayer_off_a150
    [offsetof(GUI::GUIPopupLayer, a150) == 0x150 ? 1 : -1];
typedef char GUI__GUIPopupLayer_off_a178
    [offsetof(GUI::GUIPopupLayer, a178) == 0x178 ? 1 : -1];
typedef char GUI__GUIPopupLayer_off_a1a0
    [offsetof(GUI::GUIPopupLayer, a1a0) == 0x1A0 ? 1 : -1];
typedef char GUI__GUIPopupLayer_off_a1c8
    [offsetof(GUI::GUIPopupLayer, a1c8) == 0x1C8 ? 1 : -1];
typedef char GUI__GUIPopupLayer_off_a1f0
    [offsetof(GUI::GUIPopupLayer, a1f0) == 0x1F0 ? 1 : -1];
typedef char GUI__GUIPopupLayer_off_a200
    [offsetof(GUI::GUIPopupLayer, a200) == 0x200 ? 1 : -1];
typedef char GUI__GUIPopupLayer_off_a210
    [offsetof(GUI::GUIPopupLayer, a210) == 0x210 ? 1 : -1];
typedef char GUI__GUIPopupLayer_off_a238
    [offsetof(GUI::GUIPopupLayer, a238) == 0x238 ? 1 : -1];
typedef char GUI__GUIPopupLayer_off_a260
    [offsetof(GUI::GUIPopupLayer, a260) == 0x260 ? 1 : -1];
typedef char GUI__GUIPopupLayer_off_a288
    [offsetof(GUI::GUIPopupLayer, a288) == 0x288 ? 1 : -1];
typedef char GUI__GUIPopupLayer_off_a2b0
    [offsetof(GUI::GUIPopupLayer, a2b0) == 0x2B0 ? 1 : -1];
typedef char GUI__GUIPopupLayer_off_a2d8
    [offsetof(GUI::GUIPopupLayer, a2d8) == 0x2D8 ? 1 : -1];
typedef char GUI__GUIPopupLayer_off_a300
    [offsetof(GUI::GUIPopupLayer, a300) == 0x300 ? 1 : -1];
typedef char GUI__GUIPopupLayer_off_a328
    [offsetof(GUI::GUIPopupLayer, a328) == 0x328 ? 1 : -1];
typedef char GUI__GUIPopupLayer_off_a350
    [offsetof(GUI::GUIPopupLayer, a350) == 0x350 ? 1 : -1];
typedef char GUI__GUIPopupLayer_off_a360
    [offsetof(GUI::GUIPopupLayer, a360) == 0x360 ? 1 : -1];
typedef char GUI__GUIPopupLayer_off_a370
    [offsetof(GUI::GUIPopupLayer, a370) == 0x370 ? 1 : -1];
typedef char
    GUI__GUIPopupLayer_size[sizeof(GUI::GUIPopupLayer) == 0x380 ? 1 : -1];
typedef char
    GUIPopupLayer_size_check[sizeof(GUI::GUIPopupLayer) == 0x380 ? 1 : -1];
