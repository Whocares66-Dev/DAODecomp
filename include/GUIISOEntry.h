#pragma once
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"

// AddCountryEntry allocates 0xA8 bytes at 0x0061C5A5.
class GUIISOEntry : public SmartData::SmartObject
{
  public:
    virtual ~GUIISOEntry(); // 0x0061B1F0, slot 4 points to the deleting destructor at 0x0061BEF0
    GUIISOEntry(const ECBase::ECString *code, const ECBase::ECString *displayName); // 0x0061BD50

    SmartData::Attribute<ECBase::ECString> isoCode; // +0x58
    SmartData::Attribute<ECBase::ECString> name;    // +0x80
};
