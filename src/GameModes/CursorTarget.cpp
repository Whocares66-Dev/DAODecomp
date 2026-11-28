#include "CursorTarget.h"
#include "GameModeExplore.h"

// From src/GameModes/0x0070C520_CursorTarget_CursorTarget.cpp
// FUNCTION: 0x0070C520
CursorTarget::CursorTarget() : attr(0), center(0, 0, 0), direction(0, 0, 0)
{
    ((GameModeExplore *)this)->ResetAbilityTargeting();
}

// From src/GameModes/0x0070C770_CursorTarget_CursorTarget.cpp
// FUNCTION: 0x0070C770
CursorTarget::~CursorTarget()
{
}
