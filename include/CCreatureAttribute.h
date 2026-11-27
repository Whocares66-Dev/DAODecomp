#pragma once
// Drafted by tools/gen_headers.py for CCreatureAttribute: verify and fix; every
// line is from what matched files prove. sizeof 0x98 (structs.csv / matched
// files), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include <stddef.h>

class CCreatureAttribute : public SmartData::SmartObject {
public:
  virtual ~CCreatureAttribute(); // override slot 4, 0x006A99D0
  // virtual ~CCreatureAttribute();  // override slot 2 of the table at +8,
  // 0x006A9920 (not declared: secondary table) virtual ~CCreatureAttribute();
  // // override slot 1 of the table at +28, 0x006A9900 (not declared: secondary
  // table) virtual ~CCreatureAttribute();  // override slot 0 of the table at
  // +32, 0x006A9910 (not declared: secondary table)
  CCreatureAttribute(); // 0x006A96C0

  SmartData::Attribute<float> base;     // +0x58 structs.csv
  SmartData::Attribute<float> current;  // +0x68 structs.csv
  SmartData::Attribute<float> total;    // +0x78 structs.csv
  SmartData::Attribute<float> modifier; // +0x88 structs.csv
};
typedef char CCreatureAttribute_off_base
    [offsetof(CCreatureAttribute, base) == 0x58 ? 1 : -1];
typedef char CCreatureAttribute_off_current
    [offsetof(CCreatureAttribute, current) == 0x68 ? 1 : -1];
typedef char CCreatureAttribute_off_total
    [offsetof(CCreatureAttribute, total) == 0x78 ? 1 : -1];
typedef char CCreatureAttribute_off_modifier
    [offsetof(CCreatureAttribute, modifier) == 0x88 ? 1 : -1];
typedef char
    CCreatureAttribute_size[sizeof(CCreatureAttribute) == 0x98 ? 1 : -1];
