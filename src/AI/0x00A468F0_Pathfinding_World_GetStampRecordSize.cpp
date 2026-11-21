#include "Pathfinding/AreaGridMap.h"  // verified class header (tools/adopt.py)
namespace Pathfinding {



class Pathfinder {
public:
    Pathfinder();
    ~Pathfinder();
    char pad[0xDC];
};

class World {
public:
    int GetStampRecordSize(int areaId, float radius);
    AreaGridMap* areaGrids;
    Pathfinder pathfinder;
};

}

double __cdecl ceil(double x);
extern "C" int _ftol2_sse();

// FUNCTION: 0x00A468F0
int Pathfinding::World::GetStampRecordSize(int areaId, float radius)
{
    int* grid = (int*)areaGrids->Find(areaId);
    if (grid != 0) {
        int g = *grid;
        if (g != 0 && *(int*)(g + 0x20) > 0 && *(int*)(g + 0x24) > 0) {
            volatile float d = *(float*)(g + 0x30);
            float q = (radius + radius) / d;
            float a = (float)ceil((double)q);
            int n = (int)a;
            float c = (float)((double)(n * n) * 0.125);
            float b = (float)ceil((double)c);
            return (int)b;
        }
    }
    return -1;
}
