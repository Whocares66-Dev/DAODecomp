#pragma once
// ClassRank: RTTI base SmartData::SmartObject (+0); vftables 0x00B0FB28 (5
// slots), _at_8, _at_1c, _at_20. The two attributes read by
// CCCreature::ForScript_GetClassRank (0x006B15B6, 0x006B15E0).
#include "SmartData/SmartObject.h"

class ClassRank : public SmartData::SmartObject
{
  public:
    ClassRank();                                // 0x006A9D20
    SmartData::Attribute<unsigned int> classId; // +0x58 "ClassID" (0x006A9D20), compared with the class asked
                                                // for (~ClassRank 0x006A9EA0: ~Attribute<unsigned int>
                                                // 0x004A9770)
    SmartData::Attribute<unsigned int> rank;    // +0x68 "Rank", returned: the rank (~Attribute<unsigned int>
                                                // 0x004A9770)
};

typedef char ClassRank_unk58_at_0x58[sizeof(SmartData::SmartObject) == 0x58 ? 1 : -1];
