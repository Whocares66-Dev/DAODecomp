#pragma once
// Drafted by tools/gen_headers.py for SaveFileInfo: verify and fix; every line
// is from what matched files prove. sizeof 0x180 (structs.csv / matched files),
// 0 virtual slots own, 1 overrides.
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <stddef.h>

class SaveFileInfo : public SmartData::SmartObject
{
  public:
    virtual ~SaveFileInfo(); // override slot 4, 0x006CCF10
    // virtual ~SaveFileInfo();  // override slot 2 of the table at +8, 0x006CBC10
    // (not declared: secondary table) virtual ~SaveFileInfo();  // override slot
    // 1 of the table at +28, 0x006CBBF0 (not declared: secondary table) virtual
    // ~SaveFileInfo();  // override slot 0 of the table at +32, 0x006CBC00 (not
    // declared: secondary table)
    SaveFileInfo(int slot, int saveType, unsigned int low, unsigned int high,
                 const ECBase::ECString &name); // 0x006CCA00

    unsigned int keyLow;                               // +0x58
    unsigned int keyHigh;                              // +0x5C
    SmartData::Attribute<int> slot;                    // +0x60: "Slot"
    SmartData::Attribute<int> saveType;                // +0x70: "SaveType"
    SmartData::Attribute<ECBase::ECString> name;       // +0x80: "Name"
    SmartData::Attribute<int> classID;                 // +0xA8: "ClassID"
    SmartData::Attribute<ECBase::ECString> area;       // +0xB8: "Area"
    SmartData::Attribute<ECBase::ECString> story;      // +0xE0: "Story"
    SmartData::Attribute<ECBase::ECString> screenshot; // +0x108: "Screenshot"
    SmartData::Attribute<ECBase::ECString> timePlayed; // +0x130: "TimePlayed"
    SmartData::Attribute<ECBase::ECString> lastPlayed; // +0x158: "LastPlayed"
};
typedef char SaveFileInfo_size[sizeof(SaveFileInfo) == 0x180 ? 1 : -1];
