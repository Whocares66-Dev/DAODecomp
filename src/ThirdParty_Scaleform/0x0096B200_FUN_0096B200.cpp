// Candidate for 0x00A62610 MovementPath::ClearWaypoints. Check: python tools/daocheck.py <this file>

#include "MovementPath.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x0096B200
void MovementPath::ClearWaypoints()
{
    // This function's original receiver stores its path at byte offset 0x1b0.
    Pathfinding::Path* path = *reinterpret_cast<Pathfinding::Path**>(
        reinterpret_cast<char*>(this) + 0x1b0);
    if (path != 0) {
        path->ClearWaypoints();
    }
}
