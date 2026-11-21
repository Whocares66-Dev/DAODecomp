void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    unsigned int size() const;
    __forceinline unsigned int checkedSize() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    __forceinline const T& operator[](unsigned int index) const {
        if (!(index < checkedSize())) {
            _invalid_parameter_noinfo();
        }
        return first[index];
    }
};
}

namespace Pathfinding {

struct Vector3 {
    float x;
    float y;
    float z;
};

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

class Path {
public:
    void* GetWaypoint(int index);
    int GetPointCount();
    void AddWaypoint(const Vector3& point);
};

class Pathfinder {
public:
    float Distance2D(float* a, float* b);
    void AppendCellPath(PathfinderTailState* state, Path* path, const std::vector<unsigned int>& cells, int cut, bool firstLeg);
    char pad0[0xd8];
    AreaGridEntry* areaGrid;
};

}

// FUNCTION: 0x00A4C630
void Pathfinding::Pathfinder::AppendCellPath(PathfinderTailState* state, Path* path, const std::vector<unsigned int>& cells, int cut, bool firstLeg)
{
    if (areaGrid == 0) {
        return;
    }
    Grid* grid = areaGrid->grid;
    int count = cells.checkedSize();
    unsigned int start = 0;
    if (firstLeg) {
        start = 1;
    }
    for (unsigned int i = start; i < cells.size() - 1 - cut; ++i) {
        unsigned int column = cells[count - i - 1] >> 16;
        Vector4A position;
        int row = (unsigned short)cells[count - i - 1];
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
