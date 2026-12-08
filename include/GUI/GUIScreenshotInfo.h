#pragma once
// Drafted by tools/gen_headers.py for GUI::GUIScreenshotInfo: verify and fix;
// every line is from what matched files prove. sizeof 0x1F0 (structs.csv /
// matched files), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <stddef.h>
namespace ECBase
{
class ECString;
}

namespace GUI
{
class GUIScreenshotInfo : public SmartData::SmartObject
{
  public:
    virtual ~GUIScreenshotInfo(); // override slot 4, 0x00624120
    // virtual ~GUIScreenshotInfo();  // override slot 2 of the table at +8,
    // 0x00623FD0 (not declared: secondary table) virtual ~GUIScreenshotInfo(); //
    // override slot 1 of the table at +28, 0x00623FB0 (not declared: secondary
    // table) virtual ~GUIScreenshotInfo();  // override slot 0 of the table at
    // +32, 0x00623FC0 (not declared: secondary table)
    GUIScreenshotInfo(); // 0x00623BC0
    void Init(const ECBase::ECString *a, const ECBase::ECString *b, const ECBase::ECString *c,
              const ECBase::ECString *d, const ECBase::ECString *e, const ECBase::ECString *f,
              const ECBase::ECString *g, const ECBase::ECString *h, bool i, bool j, bool k, bool l); // 0x00622350

    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a58; // +0x58
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a80; // +0x80
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        aa8; // +0xA8
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        ad0; // +0xD0
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        af8; // +0xF8
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a120; // +0x120
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a148; // +0x148
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a170; // +0x170
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a198; // +0x198
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a1a8; // +0x1A8
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr1b8; // +0x1B8
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a1c8; // +0x1C8
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a1d8;           // +0x1D8
    int category;       // +0x1E8
    bool loaded;        // +0x1EC
    char pad_01ED[0x3]; // +0x1ED to the end, nothing proves a field
};
} // namespace GUI
