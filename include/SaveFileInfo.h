#pragma once
// Drafted by tools/gen_headers.py for SaveFileInfo: verify and fix; every line is from what matched files prove.
// sizeof 0x180 (structs.csv / matched files), 0 virtual slots own, 1 overrides.
#include "SmartData/SmartObject.h"
#include <stddef.h>
namespace ECBase { class ECString; }

class SaveFileInfo : public SmartData::SmartObject {
public:
    virtual ~SaveFileInfo();  // override slot 4, 0x006CCF10
    // virtual ~SaveFileInfo();  // override slot 2 of the table at +8, 0x006CBC10 (not declared: secondary table)
    // virtual ~SaveFileInfo();  // override slot 1 of the table at +28, 0x006CBBF0 (not declared: secondary table)
    // virtual ~SaveFileInfo();  // override slot 0 of the table at +32, 0x006CBC00 (not declared: secondary table)
    SaveFileInfo(int slot, int saveType, unsigned int low, unsigned int high, const ECBase::ECString& name);  // 0x006CCA00

    char pad_0058[0x128];  // +0x58 to the end, nothing proves a field
};
typedef char SaveFileInfo_size[sizeof(SaveFileInfo) == 0x180 ? 1 : -1];
