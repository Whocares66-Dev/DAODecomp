#include "CCArea.h"

// FUNCTION: 0x006863C0
TeamMap* CCArea::GetTeamMapForType(int object_type)
{
    TeamMap* found = teamMaps.FindValue(object_type);
    if (found != 0) {
        return found;
    }
    TeamMap* value = new TeamMap();
    teamMaps.entries.insert(std::pair<const int, TeamMap*>(object_type, value));
    return value;
}
