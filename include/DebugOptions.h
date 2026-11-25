#pragma once
// DebugOptions: the debug-option block of CClientOptions (+0x57C, 0x2F8 bytes: the next member starts at +0x874). A
// SmartObject (vftable slot 4 is the destructor 0x005E5EF0, deleting; constructor 0x006F8A80, destructor 0x006F9CE0).
// Its members (a run of Attributes and the slider range map) are not settled: the bytes after the base are padding.
#include "SmartData/SmartObject.h"

class DebugOptions : public SmartData::SmartObject {
public:
    DebugOptions();                            // 0x006F8A80
    DebugOptions(const DebugOptions& other);   // 0x005E5C20
    virtual ~DebugOptions();                   // 0x006F9CE0
    float* GetSliderRange(void* name);         // 0x006F87A0
    char data[0x2F8 - 0x58];                   // +0x58: unproven
};
