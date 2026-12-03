#pragma once

#include "Math/Vector4f.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include <stddef.h>

class CursorTarget
{
  public:
    CursorTarget();
    ~CursorTarget();
    void ResetAbilityTargeting();                       // 0x0070AB60
    void DeliverTargetEvent(int targetId, void *point); // 0x0070D8D0
    int GetAimTargetType();                             // 0x0070ABE0
    SmartData::Attribute<int> attr; // +0x0 (the constructor 0x0070C520 calls the attribute constructor
                                    // on this, and stores no vftable)
    int areaRow;                    // +0x10 own, 1 files; also: int32_t areaRow (structs.csv, 1
                                    // files)
    int shape;                      // +0x14 own, 1 files; also: int32_t shape (structs.csv, 1 files)
    float size;                     // +0x18 own, 1 files
    float length;                   // +0x1C own, 1 files
    Math::Vector4f center;          // +0x20 own, 1 files
    Math::Vector4f direction;       // +0x30 own, 1 files
    int ability;                    // +0x40 own, 1 files; also: int32_t ability (structs.csv, 1
                                    // files)
    int abilityType;                // +0x44 own, 1 files; also: int32_t abilityType
                                    // (structs.csv, 1 files)
    unsigned int item;              // +0x48 own, 1 files; also: uint32_t item (structs.csv, 1 files)
    int targetType;                 // +0x4C own, 1 files; also: int32_t targetType (structs.csv,
                                    // 1 files)
    int caster;                     // +0x50 own, 1 files; also: ObjectId caster (structs.csv, 1
                                    // files)
    int scriptRequest;              // +0x54 (BeginScriptTargeting 0x0070BB70, GetAimTargetType
                                    // 0x0070ABE0)
    int unk58;                      // +0x58
    int scriptArg3;                 // +0x5C (BeginScriptTargeting 0x0070BB70)
    int scriptArg4;                 // +0x60 (BeginScriptTargeting 0x0070BB70)
    int scriptArg5;                 // +0x64 (BeginScriptTargeting 0x0070BB70)
    ECBase::ECString scriptName;    // +0x68 own, 2 files
};

typedef char CursorTarget_areaRow_at_0x10[offsetof(CursorTarget, areaRow) == 0x10 ? 1 : -1];
typedef char CursorTarget_scriptRequest_at_0x54[offsetof(CursorTarget, scriptRequest) == 0x54 ? 1 : -1];
typedef char CursorTarget_scriptName_at_0x68[offsetof(CursorTarget, scriptName) == 0x68 ? 1 : -1];
