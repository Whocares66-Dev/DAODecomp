#pragma once
// sizeof 0x98; 0 virtual slots of its own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include <stddef.h>

class CCreatureAttribute : public SmartData::SmartObject
{
  public:
    virtual ~CCreatureAttribute(); // override slot 4, 0x006A99D0
    // virtual ~CCreatureAttribute();  // override slot 2 of the table at +8,
    // 0x006A9920 (not declared: secondary table) virtual ~CCreatureAttribute();
    // // override slot 1 of the table at +28, 0x006A9900 (not declared: secondary
    // table) virtual ~CCreatureAttribute();  // override slot 0 of the table at
    // +32, 0x006A9910 (not declared: secondary table)
    CCreatureAttribute(); // 0x006A96C0

    SmartData::Attribute<float> base;     // +0x58
    SmartData::Attribute<float> current;  // +0x68
    SmartData::Attribute<float> total;    // +0x78
    SmartData::Attribute<float> modifier; // +0x88
};
