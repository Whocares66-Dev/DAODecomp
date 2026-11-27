#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GUI::GUIJournal: verify and fix; every
// line is from what matched files prove. sizeof 0x280 (structs.csv / matched
// files), 0 virtual slots own, 6 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "ECBase/ECString.h"
#include "GUI/GUIScene.h"
#include <stddef.h>
namespace GUI {
class GUIJournal : public GUI::GUIScene {
public:
  DAO_DECLARE_CLASS_INFO_MEMBER(
      static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
  virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x00708080
  virtual SmartData::SmartObject *Clone();     // override slot 1, 0x00708360
  virtual int RegisterClass();                 // override slot 2, 0x007080B0
  virtual ~GUIJournal(); // override slot 4, 0x007083D0 (body 0x00707F10)
  virtual void OnShow(); // override slot 5, 0x00708280
  virtual void Close();  // override slot 6, 0x00707CB0
  // virtual ~GUIJournal();  // override slot 2 of the table at +8, 0x00708050
  // (not declared: secondary table) virtual ~GUIJournal();  // override slot 1
  // of the table at +28, 0x00708060 (not declared: secondary table) virtual
  // ~GUIJournal();  // override slot 0 of the table at +32, 0x00708070 (not
  // declared: secondary table)
  GUIJournal(const GUIJournal &other); // 0x007080F0
  GUIJournal();                        // 0x007083F0
  // the argument goes straight to a120's (Attribute<ECString>, +0x120) slot 21
  // setter (push at 0x00707E6F)
  void GoToCodex(const ECBase::ECString &codex); // 0x00707E30
  // the argument goes on to a258's (Attribute<ECString>, +0x258) slot 21 setter
  // (tail jump at 0x00707F05)
  void GoToJournalPRCTab(const ECBase::ECString &contentId); // 0x00707EA0
  void
  GoToQuest(const ECBase::ECString &quest,
            unsigned char
                completed); // 0x00707DB0 (ret 8; HandleMessage_GoToQuestMessage
                            // 0x0060689B/0x00606897 pushes the message's string
                            // +4 and a movzx'd byte)

  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a0c0; // +0xC0
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a0e8; // +0xE8
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      b110; // +0x110
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a120; // +0x120
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a148; // +0x148
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a170; // +0x170
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a198; // +0x198
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a1c0; // +0x1C0
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a1e8; // +0x1E8
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a210; // +0x210
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a238; // +0x238
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      b248; // +0x248
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a258; // +0x258
};
} // namespace GUI
typedef char
    GUI__GUIJournal_off_m_c0[offsetof(GUI::GUIJournal, a0c0) == 0xC0 ? 1 : -1];
typedef char
    GUI__GUIJournal_off_a0e8[offsetof(GUI::GUIJournal, a0e8) == 0xE8 ? 1 : -1];
typedef char GUI__GUIJournal_off_m_110[offsetof(GUI::GUIJournal, b110) == 0x110
                                           ? 1
                                           : -1];
typedef char GUI__GUIJournal_off_m_120[offsetof(GUI::GUIJournal, a120) == 0x120
                                           ? 1
                                           : -1];
typedef char
    GUI__GUIJournal_off_a148[offsetof(GUI::GUIJournal, a148) == 0x148 ? 1 : -1];
typedef char
    GUI__GUIJournal_off_a170[offsetof(GUI::GUIJournal, a170) == 0x170 ? 1 : -1];
typedef char
    GUI__GUIJournal_off_a198[offsetof(GUI::GUIJournal, a198) == 0x198 ? 1 : -1];
typedef char
    GUI__GUIJournal_off_a1c0[offsetof(GUI::GUIJournal, a1c0) == 0x1C0 ? 1 : -1];
typedef char
    GUI__GUIJournal_off_a1e8[offsetof(GUI::GUIJournal, a1e8) == 0x1E8 ? 1 : -1];
typedef char
    GUI__GUIJournal_off_a210[offsetof(GUI::GUIJournal, a210) == 0x210 ? 1 : -1];
typedef char
    GUI__GUIJournal_off_a238[offsetof(GUI::GUIJournal, a238) == 0x238 ? 1 : -1];
typedef char GUI__GUIJournal_off_m_248[offsetof(GUI::GUIJournal, b248) == 0x248
                                           ? 1
                                           : -1];
typedef char GUI__GUIJournal_off_m_258[offsetof(GUI::GUIJournal, a258) == 0x258
                                           ? 1
                                           : -1];
typedef char GUI__GUIJournal_size[sizeof(GUI::GUIJournal) == 0x280 ? 1 : -1];
