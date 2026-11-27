#pragma once
// Drafted by tools/gen_headers.py for GUI::DragData: verify and fix; every line
// is from what matched files prove.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <stddef.h>

namespace GUI {
class DragData : public SmartData::SmartObject {
public:
  // No user-declared destructor: the original's is implicit. Its body at
  // 0x0060E6C0 stores none of DragData's vftables (vftable 0x00B032C0, _at_8
  // 0x00B032B0, _at_1c 0x00B03254, _at_20 0x00B0323C; stored only by the
  // constructor 0x0060DD80), as only VC8's compiler-generated destructor
  // compiles; a user-declared one, even empty, re-stores all four. (implicit)
  // virtual ~DragData();  // override slot 4, scalar deleting destructor
  // 0x0060E820 virtual ~DragData();  // override slot 2 of the table at +8,
  // 0x0060E6B0 (not declared: secondary table) virtual ~DragData();  //
  // override slot 1 of the table at +28, 0x0060E690 (not declared: secondary
  // table) virtual ~DragData();  // override slot 0 of the table at +32,
  // 0x0060E6A0 (not declared: secondary table)
  DragData(); // 0x0060DD80

  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a058; // +0x58
  SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a080; // +0x80
  SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a090; // +0x90
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a0A0; // +0xA0
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a0C8; // +0xC8
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a0F0; // +0xF0
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a118; // +0x118
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a140; // +0x140
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a168; // +0x168
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a190; // +0x190
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a1B8; // +0x1B8
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a1C8; // +0x1C8
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a1D8; // +0x1D8
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a1E8; // +0x1E8
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a1F8; // +0x1F8
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a208; // +0x208
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a218; // +0x218
};
} // namespace GUI
typedef char
    GUI__DragData_off_a058[offsetof(GUI::DragData, a058) == 0x58 ? 1 : -1];
typedef char
    GUI__DragData_off_a080[offsetof(GUI::DragData, a080) == 0x80 ? 1 : -1];
typedef char
    GUI__DragData_off_a090[offsetof(GUI::DragData, a090) == 0x90 ? 1 : -1];
typedef char
    GUI__DragData_off_a0A0[offsetof(GUI::DragData, a0A0) == 0xA0 ? 1 : -1];
typedef char
    GUI__DragData_off_a0C8[offsetof(GUI::DragData, a0C8) == 0xC8 ? 1 : -1];
typedef char
    GUI__DragData_off_a0F0[offsetof(GUI::DragData, a0F0) == 0xF0 ? 1 : -1];
typedef char
    GUI__DragData_off_a118[offsetof(GUI::DragData, a118) == 0x118 ? 1 : -1];
typedef char
    GUI__DragData_off_a140[offsetof(GUI::DragData, a140) == 0x140 ? 1 : -1];
typedef char
    GUI__DragData_off_a168[offsetof(GUI::DragData, a168) == 0x168 ? 1 : -1];
typedef char
    GUI__DragData_off_a190[offsetof(GUI::DragData, a190) == 0x190 ? 1 : -1];
typedef char
    GUI__DragData_off_a1B8[offsetof(GUI::DragData, a1B8) == 0x1B8 ? 1 : -1];
typedef char
    GUI__DragData_off_a1C8[offsetof(GUI::DragData, a1C8) == 0x1C8 ? 1 : -1];
typedef char
    GUI__DragData_off_a1D8[offsetof(GUI::DragData, a1D8) == 0x1D8 ? 1 : -1];
typedef char
    GUI__DragData_off_a1E8[offsetof(GUI::DragData, a1E8) == 0x1E8 ? 1 : -1];
typedef char
    GUI__DragData_off_a1F8[offsetof(GUI::DragData, a1F8) == 0x1F8 ? 1 : -1];
typedef char
    GUI__DragData_off_a208[offsetof(GUI::DragData, a208) == 0x208 ? 1 : -1];
typedef char
    GUI__DragData_off_a218[offsetof(GUI::DragData, a218) == 0x218 ? 1 : -1];
