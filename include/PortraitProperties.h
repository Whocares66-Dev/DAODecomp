#pragma once
// Drafted by tools/gen_headers.py for PortraitProperties: verify and fix; every line is from what matched files prove.
// sizeof 0x80 (structs.csv / matched files), 0 virtual slots own, 1 overrides.
#include "SmartData/SmartObject.h"
#include <stddef.h>
class PortraitObj;

class PortraitProperties : public SmartData::SmartObject {
public:
    virtual ~PortraitProperties();  // override slot 4, 0x006AD340
    // virtual ~PortraitProperties();  // override slot 2 of the table at +8, 0x006AA030 (not declared: secondary table)
    // virtual ~PortraitProperties();  // override slot 1 of the table at +28, 0x006AA040 (not declared: secondary table)
    // virtual ~PortraitProperties();  // override slot 0 of the table at +32, 0x006AA020 (not declared: secondary table)
    PortraitProperties();  // 0x006A9F10

    float f58;  // +0x58
    float f5c;  // +0x5C
    float f60;  // +0x60
    float f64;  // +0x64
    float f68;  // +0x68
    char obj[16];  // +0x6C, type PortraitObj has no real header yet: bytes
    float expressionTime;  // +0x7C
};
typedef char PortraitProperties_off_f58[offsetof(PortraitProperties, f58) == 0x58 ? 1 : -1];
typedef char PortraitProperties_off_f5c[offsetof(PortraitProperties, f5c) == 0x5C ? 1 : -1];
typedef char PortraitProperties_off_f60[offsetof(PortraitProperties, f60) == 0x60 ? 1 : -1];
typedef char PortraitProperties_off_f64[offsetof(PortraitProperties, f64) == 0x64 ? 1 : -1];
typedef char PortraitProperties_off_f68[offsetof(PortraitProperties, f68) == 0x68 ? 1 : -1];
typedef char PortraitProperties_off_obj[offsetof(PortraitProperties, obj) == 0x6C ? 1 : -1];
typedef char PortraitProperties_off_expressionTime[offsetof(PortraitProperties, expressionTime) == 0x7C ? 1 : -1];
typedef char PortraitProperties_size[sizeof(PortraitProperties) == 0x80 ? 1 : -1];
