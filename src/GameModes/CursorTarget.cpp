#include "../../include/CursorTarget.h"

// From src/GameModes/0x0070C520_CursorTarget_CursorTarget.cpp
// FUNCTION: 0x0070C520
CursorTarget::CursorTarget() : SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>(0) {
    ((GameModeExplore*)this)->ResetAbilityTargeting();
}

// From src/GameModes/0x0070C770_CursorTarget_CursorTarget.cpp
// FUNCTION: 0x0070C770
CursorTarget::~CursorTarget() {
}
