#include "Pathfinding/AreaGridMap.h"  // verified class header (tools/adopt.py)
namespace Pathfinding {



struct AreaGrid {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int width;
    int height;
    int unk28;
    int unk2C;
    float cellSize;
};

class World {
public:
    ~World();
    static World* s_instance;
    static void DestroyInstance();
    AreaGridMap* areaGrids;
    float GetCellSize(int areaId);
};

}

// FUNCTION: 0x00A46980
float Pathfinding::World::GetCellSize(int areaId)
{
    int* found = (int*)areaGrids->Find(areaId);
    if (found != 0) {
        Pathfinding::AreaGrid* grid = (Pathfinding::AreaGrid*)*found;
        if (grid != 0 && grid->width > 0 && grid->height > 0) {
            return grid->cellSize;
        }
    }
    return 0.5f;
}
