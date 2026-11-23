#pragma once
// CCCreature: RTTI bases CCObject (+0) and ItemPossessor (+0x440, its own 9-slot vftable 0x00B10334);
// sizeof 0xD20 (structs.csv: operator new(0xD20) at 0x0069D9B8, constructor 0x006B9ED0).
// Own members are declared at their structs.csv offsets as matched functions need them; the rest is padding.
#include "CCObject.h"
#include "ItemPossessor.h"
#include "ECBase/ECDynArray.h"

class ClassRank;

class CCCreature : public CCObject, public ItemPossessor {
public:
    int ForScript_GetClassRank(int classId);

    char pad_0444[0x544 - 0x444];
    SmartData::Attribute<ECBase::ECDynArray<ClassRank*>, SmartData::IndexedMemberLookup> classRanks;  // +0x544
    char pad_0560[0xD20 - 0x560];  // own members (structs.csv), not yet declared
};

typedef char CCCreature_ItemPossessor_at_0x440[sizeof(CCObject) == 0x440 ? 1 : -1];
typedef char CCCreature_size_0xD20[sizeof(CCCreature) == 0xD20 ? 1 : -1];
