#pragma once
// Drafted by tools/gen_headers.py for GUI::HighlightInfo: verify and fix; every
// line is from what matched files prove.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include <stddef.h>

namespace GUI {
class HighlightInfo : public SmartData::SmartObject {
public:
  virtual ~HighlightInfo(); // override slot 4, 0x0060EA40
  // virtual ~HighlightInfo();  // override slot 2 of the table at +8,
  // 0x0060E9B0 (not declared: secondary table) virtual ~HighlightInfo();  //
  // override slot 1 of the table at +28, 0x0060E990 (not declared: secondary
  // table) virtual ~HighlightInfo();  // override slot 0 of the table at +32,
  // 0x0060E9A0 (not declared: secondary table)
  HighlightInfo(); // 0x0060E840

  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attrBool58; // +0x58
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attrInt68; // +0x68
};
} // namespace GUI
typedef char GUI__HighlightInfo_off_attrBool58
    [offsetof(GUI::HighlightInfo, attrBool58) == 0x58 ? 1 : -1];
typedef char GUI__HighlightInfo_off_attrInt68
    [offsetof(GUI::HighlightInfo, attrInt68) == 0x68 ? 1 : -1];
