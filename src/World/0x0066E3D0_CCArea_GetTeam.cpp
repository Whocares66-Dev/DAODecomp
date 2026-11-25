#include "CCArea.h"

// FUNCTION: 0x0066E3D0
void* CCArea::GetTeam(int teamId, int teamType)
{
    return GetTeamMapForType(teamType)->FindValue(teamId);
}
