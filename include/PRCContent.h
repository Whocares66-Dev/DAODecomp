#pragma once
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"

class PRCContent : public SmartData::SmartObject
{
  public:
    virtual ~PRCContent(); // 0x004A9D20, deleting destructor at 0x004AAA00
    PRCContent(); // 0x004A98E0

    static int s_nextId;

    SmartData::Attribute<int> uniqueId;                 // +0x58
    SmartData::Attribute<int> dirtyFlags;               // +0x68
    SmartData::Attribute<bool> detailsViewed;           // +0x78
    SmartData::Attribute<bool> bioWareContent;          // +0x88
    SmartData::Attribute<bool> meetsRequirements;       // +0x98
    SmartData::Attribute<ECBase::ECString> gameVersion; // +0xA8 (the constructor 0x004A98E0 builds it with 0x00403280,
                                                        // in a 0x28-byte slot: extent 0xD0)
};
