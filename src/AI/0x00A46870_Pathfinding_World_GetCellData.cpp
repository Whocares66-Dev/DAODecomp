#include "Pathfinding/AreaGridMap.h"  // verified class header (tools/adopt.py)
namespace Pathfinding {

class Grid {
public:
    int RowOfPoint(float* point);
    int ColumnOfPoint(float* point);
    unsigned char CellSoundData(int row, int column);
    int GetLightSubset(int row, int column);
    char pad0[0x20];
    int columns;
    int rows;
};



class World {
public:
    bool GetCellData(void* location, void* soundOut, void* lightSubsetOut);
    AreaGridMap* areaGrids;
};

}

// FUNCTION: 0x00A46870
bool Pathfinding::World::GetCellData(void* location, void* soundOut, void* lightSubsetOut)
{
    int* entry = (int*)areaGrids->Find(*(int*)((char*)location + 0x20));
    if (entry != 0) {
        Grid* grid = (Grid*)*entry;
        if (grid != 0 && grid->columns > 0 && grid->rows > 0) {
            int row = grid->RowOfPoint((float*)location);
            int column = grid->ColumnOfPoint((float*)location);
            if (soundOut != 0) {
                *(unsigned char*)soundOut = grid->CellSoundData(row, column);
            }
            if (lightSubsetOut != 0) {
                *(int*)lightSubsetOut = grid->GetLightSubset(row, column);
            }
            return true;
        }
    }
    return false;
}
