#pragma once
// Drafted by tools/gen_headers.py for GUIISOEntry: verify and fix; every line
// is from what matched files prove. sizeof 0xA8 (structs.csv / matched files),
// 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <stddef.h>

class GUIISOEntry : public SmartData::SmartObject
{
  public:
    virtual ~GUIISOEntry(); // override slot 4, 0x0061BEF0
    // virtual ~GUIISOEntry();  // override slot 2 of the table at +8, 0x0061B280
    // (not declared: secondary table) virtual ~GUIISOEntry();  // override slot 1
    // of the table at +28, 0x0061B290 (not declared: secondary table) virtual
    // ~GUIISOEntry();  // override slot 0 of the table at +32, 0x0061B2A0 (not
    // declared: secondary table)
    GUIISOEntry(const ECBase::ECString *isoCode, const ECBase::ECString *name); // 0x0061BD50

    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        name; // +0x58
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        m80; // +0x80
};
typedef char GUIISOEntry_off_name[offsetof(GUIISOEntry, name) == 0x58 ? 1 : -1];
typedef char GUIISOEntry_off_m80[offsetof(GUIISOEntry, m80) == 0x80 ? 1 : -1];
typedef char GUIISOEntry_size[sizeof(GUIISOEntry) == 0xA8 ? 1 : -1];
