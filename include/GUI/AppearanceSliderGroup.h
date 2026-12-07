#pragma once
// Drafted by tools/gen_headers.py for GUI::AppearanceSliderGroup: verify and
// fix; every line is from what matched files prove.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "TlkString.h"
#include <stddef.h>
class LocString;

namespace GUI
{
class AppearanceSliderGroup : public SmartData::SmartObject
{
  public:
    virtual ~AppearanceSliderGroup(); // override slot 4, 0x007383F0
    // virtual ~AppearanceSliderGroup();  // override slot 2 of the table at +8,
    // 0x00738350 (not declared: secondary table) virtual
    // ~AppearanceSliderGroup();  // override slot 1 of the table at +28,
    // 0x00738330 (not declared: secondary table) virtual
    // ~AppearanceSliderGroup();  // override slot 0 of the table at +32,
    // 0x00738340 (not declared: secondary table)
    AppearanceSliderGroup(LocString *name); // 0x007381D0

    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr58; // +0x58
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        sub; // +0x8C
};
} // namespace GUI
typedef char GUI__AppearanceSliderGroup_off_attr58[offsetof(GUI::AppearanceSliderGroup, attr58) == 0x58 ? 1 : -1];
typedef char GUI__AppearanceSliderGroup_off_sub[offsetof(GUI::AppearanceSliderGroup, sub) == 0x8C ? 1 : -1];
typedef char GUI__AppearanceSliderGroup_size[sizeof(GUI::AppearanceSliderGroup) == 0x9C ? 1 : -1]; // operator new(0x9C)
                                                                                                   // at 0x0073B7FF
