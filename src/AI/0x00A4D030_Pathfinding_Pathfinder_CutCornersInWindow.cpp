struct Vector3 {
    float x, y, z;
};

namespace ECBase {
template <class T>
struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    int Count() {
        if (first == 0)
            return 0;
        return ((int)last - (int)first) / 12;
    }
};
}

namespace Pathfinding {

struct PathfinderState {
    char pad0[0x30];
    int unk30;
    char pad1[0x10];
    int unk44;
};

class Path {
public:
    char pad0[0x70];
    ECBase::ECDynArray<Vector3> waypoints;
    int GetPointCount();
};

class Pathfinder {
public:
    void CutCorner(Path* path, int i0, int i1, int i2, float size, int* outAdded, int* outChanged);
    int CutCornersInWindow(PathfinderState* state, Path* path, float size, unsigned char* outMore);
};

}

// FUNCTION: 0x00A4D030
int Pathfinding::Pathfinder::CutCornersInWindow(PathfinderState* state, Path* path, float size, unsigned char* outMore) {
    int total = 0;
    int count = path->waypoints.Count();
    int endIdx = state->unk30;
    if (count < endIdx) {
        endIdx = path->waypoints.Count();
    }
    if (endIdx - state->unk44 - 1 > 10) {
        endIdx = state->unk44 + 11;
        *outMore = 1;
        total = 0;
    }
    for (int i = state->unk44 + 1; i < endIdx - 1; i++) {
        int changed;
        int added;
        CutCorner(path, i - 1, i, i + 1, size, &added, &changed);
        i += added;
        total += added + changed;
        if (endIdx >= path->GetPointCount()) {
            endIdx = path->GetPointCount();
        }
    }
    return total;
}
