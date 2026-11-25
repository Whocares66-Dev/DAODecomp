#pragma once
// Drafted by tools/gen_headers.py for ModuleInfo: verify and fix; every line is from what matched files prove.
// sizeof 0xD0 (structs.csv / matched files), 0 virtual slots own, 1 overrides.
#include "SmartData/SmartObject.h"
#include <stddef.h>

class ModuleInfo : public SmartData::SmartObject {
public:
    virtual ~ModuleInfo();  // override slot 4, 0x005D8070
    // virtual ~ModuleInfo();  // override slot 2 of the table at +8, 0x005D6F80 (not declared: secondary table)
    // virtual ~ModuleInfo();  // override slot 1 of the table at +28, 0x005D6F60 (not declared: secondary table)
    // virtual ~ModuleInfo();  // override slot 0 of the table at +32, 0x005D6F70 (not declared: secondary table)
    ModuleInfo(void* name, void* displayName, void* description);  // 0x005D6D90

    char pad_0058[0x78];  // +0x58 to the end, nothing proves a field
};
typedef char ModuleInfo_size[sizeof(ModuleInfo) == 0xD0 ? 1 : -1];
