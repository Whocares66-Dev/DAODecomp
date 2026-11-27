#pragma once
// sizeof 0x88 (structs.csv / matched files), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "Conversation.h"
#include <stddef.h>

class ConversationLine : public SmartData::SmartObject {
public:
  virtual ~ConversationLine(); // override slot 4, 0x006ED1A0
  // virtual ~ConversationLine();  // override slot 2 of the table at +8,
  // 0x006EB6B0 (not declared: secondary table) virtual ~ConversationLine();  //
  // override slot 1 of the table at +28, 0x006EB690 (not declared: secondary
  // table) virtual ~ConversationLine();  // override slot 0 of the table at
  // +32, 0x006EB6A0 (not declared: secondary table)
  ConversationLine(unsigned int speaker_name_strref,
                   unsigned int line_strref); // 0x006ECFE0
  ConversationLine(unsigned int line_strref); // 0x006ED1C0
  void GetAnimation(unsigned int index);      // 0x007F0050
  bool GetRevertAnim(unsigned int param_2);   // 0x007F00A0

  SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attr58; // +0x58
  SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attr68; // +0x68
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attr78; // +0x78
};
typedef char ConversationLine_off_attr58
    [offsetof(ConversationLine, attr58) == 0x58 ? 1 : -1];
typedef char ConversationLine_off_attr68
    [offsetof(ConversationLine, attr68) == 0x68 ? 1 : -1];
typedef char ConversationLine_off_attr78
    [offsetof(ConversationLine, attr78) == 0x78 ? 1 : -1];
typedef char ConversationLine_size[sizeof(ConversationLine) == 0x88 ? 1 : -1];
