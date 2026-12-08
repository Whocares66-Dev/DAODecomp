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

namespace GUI
{
class DragData : public SmartData::SmartObject
{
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

    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a058; // +0x58
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a080; // +0x80
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a090; // +0x90
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a0A0; // +0xA0
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a0C8; // +0xC8
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a0F0; // +0xF0
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a118; // +0x118
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a140; // +0x140
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a168; // +0x168
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a190; // +0x190
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a1B8; // +0x1B8
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a1C8; // +0x1C8
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a1D8; // +0x1D8
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a1E8; // +0x1E8
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a1F8; // +0x1F8
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a208; // +0x208
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a218; // +0x218
};
} // namespace GUI
