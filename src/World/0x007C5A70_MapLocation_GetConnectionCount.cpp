// Candidate for 0x007C5A70 MapLocation::GetConnectionCount.

#include "MapLocationConnection.h"  // verified class header (tools/adopt.py)


class MapLocation {
public:
    char pad0[0x1C0];
    MapLocationConnection* connFirst;
    MapLocationConnection* connLast;
    MapLocationConnection* connEnd;
    unsigned int GetConnectionCount();
};

// FUNCTION: 0x007C5A70
unsigned int MapLocation::GetConnectionCount()
{
    MapLocationConnection* first = connFirst;
    if (first == 0)
        return 0;
    return ((int)connLast - (int)first) >> 4;
}
