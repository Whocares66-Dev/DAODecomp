#include "ECBase/ECDynArray.h"
#include "Pathfinding/Path.h"  // verified class header (tools/adopt.py)

// out of line in the exe: std::vector<unsigned int>::size 0x0067D390
template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;



namespace Pathfinding {

__declspec(align(16)) struct Vector4A {
    float x;
    float y;
    float z;
    float w;
};

struct PathfinderTailState {
    char pad0[0x38];
    float tailLength;
};

class Grid {
public:
    float* CellPosition(float* out, int row, int column, bool useTrace, void* area);
};

struct AreaGridEntry {
    Grid* grid;
};

class Pathfinder {
public:
    float Distance2D(float* a, float* b);
    void AppendCellPath(PathfinderTailState* state, Path* path, ECBase::ECDynArray<unsigned int>& cells, int cut, bool firstLeg);
    char pad0[0xd8];
    AreaGridEntry* areaGrid;
};

}

// FUNCTION: 0x00A4C630
void Pathfinding::Pathfinder::AppendCellPath(PathfinderTailState* state, Path* path, ECBase::ECDynArray<unsigned int>& cells, int cut, bool firstLeg)
{
    if (areaGrid == 0) {
        return;
    }
    Grid* grid = areaGrid->grid;
    int count = cells.InlineSize();
    unsigned int start = 0;
    if (firstLeg) {
        start = 1;
    }
    for (unsigned int i = start; i < cells.size() - 1 - cut; ++i) {
        unsigned int column = cells.CheckedAt(count - i - 1) >> 16;
        Vector4A position;
        int row = (unsigned short)cells.CheckedAt(count - i - 1);
        float* result = grid->CellPosition(&position.x, row, column, false, 0);
        Vector3 waypoint;
        waypoint.x = result[0];
        waypoint.y = result[1];
        waypoint.z = result[2];
        path->AddWaypoint(waypoint);
        if (path->GetPointCount() > 1) {
            state->tailLength = Distance2D(
                (float*)path->GetWaypoint(path->GetPointCount() - 1),
                (float*)path->GetWaypoint(path->GetPointCount() - 2)) + state->tailLength;
        }
    }
}
