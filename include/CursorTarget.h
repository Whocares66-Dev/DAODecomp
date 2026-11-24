#pragma once
#define DAOH_NOUNION
#define DAOH_HAS_Math_Vector4f

#include "Math/Vector4f.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include <GameModeExplore.h>

class CursorTarget {
public:
    CursorTarget();
    ~CursorTarget();
    SmartData::Attribute<int> attr;  // +0x0 (the constructor 0x0070C520 calls the attribute constructor on this, and stores no vftable)
    int areaRow;  // +0x10 own, 1 files; also: int32_t areaRow (structs.csv, 1 files)
    int shape;  // +0x14 own, 1 files; also: int32_t shape (structs.csv, 1 files)
    float size;  // +0x18 own, 1 files
    float length;  // +0x1C own, 1 files
    Math::Vector4f center;  // +0x20 own, 1 files
    Math::Vector4f direction;  // +0x30 own, 1 files
    int ability;  // +0x40 own, 1 files; also: int32_t ability (structs.csv, 1 files)
    int abilityType;  // +0x44 own, 1 files; also: int32_t abilityType (structs.csv, 1 files)
    unsigned int item;  // +0x48 own, 1 files; also: uint32_t item (structs.csv, 1 files)
    int targetType;  // +0x4C own, 1 files; also: int32_t targetType (structs.csv, 1 files)
    int caster;  // +0x50 own, 1 files; also: ObjectId caster (structs.csv, 1 files)
    char pad_0054[0x14];  // +0x54 unproven
    ECBase::ECString unk68;  // +0x68 own, 2 files
};

typedef char CursorTarget_areaRow_at_0x10[sizeof(SmartData::Attribute<int>) == 0x10 ? 1 : -1];
