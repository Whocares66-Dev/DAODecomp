#include "Pathfinding/AreaGridMap.h"  // verified class header (tools/adopt.py)
namespace Pathfinding {

struct AreaGrid {
    char pad0[0x20];
    int width;
    int height;
    char pad1[0x34 - 0x28];
    float clearance;
};



class World {
public:
    AreaGridMap* areaGrids;
    float GetClearance(int* areaId);
};

// FUNCTION: 0x00A46830
float World::GetClearance(int* areaId)
{
    float result = 1.0f;
    if (areaGrids != 0) {
        int grid = areaGrids->Find(*areaId);
        if (grid != 0) {
            AreaGrid* g = *(AreaGrid**)grid;
            if (g != 0 && g->width > 0 && g->height > 0) {
                result = g->clearance;
            }
        }
    }
    return result;
}

}
