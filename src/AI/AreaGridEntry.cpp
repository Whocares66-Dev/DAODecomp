#include "Pathfinding/AreaGridMap.h"
#include "Pathfinding/Grid.h"

// FUNCTION: 0x00A48570
Pathfinding::AreaGridEntry::~AreaGridEntry()
{
    Grid *grid = reinterpret_cast<Grid *>(unk0);
    if (grid != 0)
    {
        delete grid;
        unk0 = 0;
    }
}
