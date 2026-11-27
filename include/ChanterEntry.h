#pragma once
// sizeof 0x124 (structs.csv / matched files), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include "TlkString.h"
#include <stddef.h>

class ChanterEntry : public SmartData::SmartObject {
public:
  // No user-declared destructor: the original's is implicit. Its body at
  // 0x006ECF20 stores none of ChanterEntry's vftables (vftable 0x00B14108,
  // _at_8 0x00B140F8, _at_1c 0x00B1409C, _at_20 0x00B14088; stored only by the
  // constructor 0x006ECC40), as only VC8's compiler-generated destructor
  // compiles; a user-declared one, even empty, re-stores all four. (implicit)
  // virtual ~ChanterEntry();  // override slot 4, scalar deleting destructor
  // 0x006ECFC0 virtual ~ChanterEntry();  // override slot 2 of the table at +8,
  // 0x006ECF10 (not declared: secondary table) virtual ~ChanterEntry();  //
  // override slot 1 of the table at +28, 0x006ECEF0 (not declared: secondary
  // table) virtual ~ChanterEntry();  // override slot 0 of the table at +32,
  // 0x006ECF00 (not declared: secondary table)
  ChanterEntry(); // 0x006ECC40

  SmartData::Attribute<TlkString> name;           // +0x58 structs.csv
  SmartData::Attribute<TlkString> journalText;    // +0x8C structs.csv
  SmartData::Attribute<bool> accepted;            // +0xC0
  SmartData::Attribute<ECBase::ECString> plotRef; // +0xD0 structs.csv
  int acceptFlag;                                 // +0xF8
  SmartData::Attribute<ECBase::ECString>
      field_FC; // +0xFC (destroyed first by ~ChanterEntry 0x006ECF20:
                // ~Attribute<ECString> 0x00403310), to the end 0x124
};
typedef char
    ChanterEntry_off_name[offsetof(ChanterEntry, name) == 0x58 ? 1 : -1];
typedef char ChanterEntry_off_journalText
    [offsetof(ChanterEntry, journalText) == 0x8C ? 1 : -1];
typedef char ChanterEntry_off_accepted[offsetof(ChanterEntry, accepted) == 0xC0
                                           ? 1
                                           : -1];
typedef char
    ChanterEntry_off_plotRef[offsetof(ChanterEntry, plotRef) == 0xD0 ? 1 : -1];
typedef char ChanterEntry_off_acceptFlag
    [offsetof(ChanterEntry, acceptFlag) == 0xF8 ? 1 : -1];
typedef char ChanterEntry_off_field_FC[offsetof(ChanterEntry, field_FC) == 0xFC
                                           ? 1
                                           : -1];
typedef char ChanterEntry_size[sizeof(ChanterEntry) == 0x124 ? 1 : -1];
