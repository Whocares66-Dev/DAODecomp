#pragma once
// Drafted by tools/gen_headers.py for PRCContent: verify and fix; every line is
// from what matched files prove. sizeof 0xD0 (structs.csv / matched files), 0
// virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include <stddef.h>
class AttrStr;

class PRCContent : public SmartData::SmartObject {
public:
  virtual ~PRCContent(); // override slot 4, 0x004AAA00
  // virtual ~PRCContent();  // override slot 2 of the table at +8, 0x004A9D10
  // (not declared: secondary table) virtual ~PRCContent();  // override slot 1
  // of the table at +28, 0x004A9CF0 (not declared: secondary table) virtual
  // ~PRCContent();  // override slot 0 of the table at +32, 0x004A9D00 (not
  // declared: secondary table)
  PRCContent(); // 0x004A98E0

  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a58; // +0x58
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a68; // +0x68
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a78; // +0x78
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a88; // +0x88
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      a98; // +0x98
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      aA8; // +0xA8 (the constructor 0x004A98E0 builds it with 0x00403280, in a
           // 0x28-byte slot: extent 0xD0)
};
typedef char PRCContent_off_a58[offsetof(PRCContent, a58) == 0x58 ? 1 : -1];
typedef char PRCContent_off_a68[offsetof(PRCContent, a68) == 0x68 ? 1 : -1];
typedef char PRCContent_off_a78[offsetof(PRCContent, a78) == 0x78 ? 1 : -1];
typedef char PRCContent_off_a88[offsetof(PRCContent, a88) == 0x88 ? 1 : -1];
typedef char PRCContent_off_a98[offsetof(PRCContent, a98) == 0x98 ? 1 : -1];
typedef char PRCContent_off_aA8[offsetof(PRCContent, aA8) == 0xA8 ? 1 : -1];
typedef char PRCContent_size[sizeof(PRCContent) == 0xD0 ? 1 : -1];
