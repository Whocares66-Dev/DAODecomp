#pragma once
// Drafted by tools/gen_headers.py for GUI::GeneralScoreboardEntry: verify and
// fix; every line is from what matched files prove. sizeof 0xD0 (structs.csv /
// matched files), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <stddef.h>

namespace GUI {
class GeneralScoreboardEntry : public SmartData::SmartObject {
public:
  // No user-declared destructor: the original's is implicit. Its body at
  // 0x0072D140 stores none of GeneralScoreboardEntry's vftables (vftable
  // 0x00B197A8, _at_8 0x00B19798, _at_1c 0x00B1973C, _at_20 0x00B19728; stored
  // only by the constructor 0x0072CDD0), as only VC8's compiler-generated
  // destructor compiles; a user-declared one, even empty, re-stores all four.
  // (implicit) virtual ~GeneralScoreboardEntry();  // override slot 4, scalar
  // deleting destructor 0x0072D1F0 virtual ~GeneralScoreboardEntry();  //
  // override slot 2 of the table at +8, 0x0072D130 (not declared: secondary
  // table) virtual ~GeneralScoreboardEntry();  // override slot 1 of the table
  // at +28, 0x0072D110 (not declared: secondary table) virtual
  // ~GeneralScoreboardEntry();  // override slot 0 of the table at +32,
  // 0x0072D120 (not declared: secondary table)
  GeneralScoreboardEntry(); // 0x0072CDD0

  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attr58; // +0x58
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attr80; // +0x80
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attr90; // +0x90
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attrA0; // +0xA0
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attrB0; // +0xB0
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attrC0; // +0xC0
};
} // namespace GUI
typedef char GUI__GeneralScoreboardEntry_off_attr58
    [offsetof(GUI::GeneralScoreboardEntry, attr58) == 0x58 ? 1 : -1];
typedef char GUI__GeneralScoreboardEntry_off_attr80
    [offsetof(GUI::GeneralScoreboardEntry, attr80) == 0x80 ? 1 : -1];
typedef char GUI__GeneralScoreboardEntry_off_attr90
    [offsetof(GUI::GeneralScoreboardEntry, attr90) == 0x90 ? 1 : -1];
typedef char GUI__GeneralScoreboardEntry_off_attrA0
    [offsetof(GUI::GeneralScoreboardEntry, attrA0) == 0xA0 ? 1 : -1];
typedef char GUI__GeneralScoreboardEntry_off_attrB0
    [offsetof(GUI::GeneralScoreboardEntry, attrB0) == 0xB0 ? 1 : -1];
typedef char GUI__GeneralScoreboardEntry_off_attrC0
    [offsetof(GUI::GeneralScoreboardEntry, attrC0) == 0xC0 ? 1 : -1];
typedef char GUI__GeneralScoreboardEntry_size
    [sizeof(GUI::GeneralScoreboardEntry) == 0xD0 ? 1 : -1];
