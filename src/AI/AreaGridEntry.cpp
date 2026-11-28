#include "Pathfinding/AreaGridMap.h"
#include "Pathfinding/Grid.h"

// FUNCTION: 0x00A48570
Pathfinding::AreaGridEntry::~AreaGridEntry()
{
    if (grid != 0)
    {
        delete grid;
        grid = 0;
    }
}

// FUNCTION: 0x00A48D90
Pathfinding::AreaGridEntry::AreaGridEntry(AreaGridBounds bounds, bool loadAbstraction, void *extra)
{
    grid = new Grid();
    Load(bounds, loadAbstraction, extra);
}
