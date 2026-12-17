#pragma once

#include "Math/Vector4f.h"
#include "Pathfinding/Vector4f.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include <stddef.h>

class CursorTarget
{
  public:
    CursorTarget();
    ~CursorTarget();
    void ResetAbilityTargeting();                                 // 0x0070AB60
    void DeliverTargetEvent(int targetId, Math::Vector4f *point); // 0x0070D8D0
    int GetAimTargetType();                                       // 0x0070ABE0
    SmartData::Attribute<int> attr;  // +0x0 (the constructor 0x0070C520 calls the attribute constructor
                                     // on this, and stores no vftable)
    int areaRow;                     // +0x10
    int shape;                       // +0x14
    float size;                      // +0x18
    float length;                    // +0x1C
    Pathfinding::Vector4f center;    // +0x20
    Pathfinding::Vector4f direction; // +0x30
    int ability;                     // +0x40
    int abilityType;                 // +0x44
    unsigned int item;               // +0x48
    int targetType;                  // +0x4C
    int caster;                      // +0x50
    int scriptRequest;               // +0x54 (BeginScriptTargeting 0x0070BB70, GetAimTargetType
                                     // 0x0070ABE0)
    int unk58;                       // +0x58
    int scriptEventType;             // +0x5C (BeginScriptTargeting 0x0070BB70; DeliverTargetEvent 0x0070D8D0
                                     // sets the event's type from it)
    int scriptCallerId;              // +0x60 (BeginScriptTargeting 0x0070BB70; DeliverTargetEvent's
                                     // DeliverNow caller)
    int scriptTargetId;              // +0x64 (BeginScriptTargeting 0x0070BB70; DeliverTargetEvent's
                                     // DeliverNow target)
    ECBase::ECString scriptName;     // +0x68
};
