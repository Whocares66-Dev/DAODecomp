#include "Pathfinding/AreaGridMap.h"  // verified class header (tools/adopt.py)
namespace Pathfinding {



class Grid {
public:
    char pad0[0x20];
    int columns;
    int rows;
    int RowOfPoint(float* point);
    int ColumnOfPoint(float* point);
    float CellHeight(int row, int column);
};

class World {
public:
    AreaGridMap* areaGrids;
    float GetCellHeight(int areaId, void* position);
};

// FUNCTION: 0x00A473A0
float World::GetCellHeight(int areaId, void* position)
{
    int* entry = (int*)areaGrids->Find(areaId);
    if (entry != 0) {
        Grid* grid = (Grid*)*entry;
        if (grid != 0 && grid->columns > 0 && grid->rows > 0) {
            int row = grid->RowOfPoint((float*)position);
            int column = grid->ColumnOfPoint((float*)position);
            return grid->CellHeight(row, column);
        }
    }
    return 0.0f;
}

}
