namespace Pathfinding {

struct PathfinderState {
    char pad0[1];
    char flag1;
    char pad2[0x42];
    int unk44;
};

struct PathSearchData {
    char pad0[0x70];
    int range[3];
};

class Pathfinder {
public:
    static bool __stdcall NeedsSmoothing(PathfinderState* self, PathSearchData** data);
};

}

// FUNCTION: 0x00A4C520
bool __stdcall Pathfinding::Pathfinder::NeedsSmoothing(PathfinderState* self, PathSearchData** data)
{
    if (self->flag1 != 0) {
        return true;
    }
    PathSearchData* d = *data;
    int* r = d->range;
    int first = r[1];
    int n;
    if (first == 0) {
        n = 0;
    } else {
        n = (r[2] - first) / 12;
    }
    if (n - self->unk44 >= 2) {
        return true;
    }
    return false;
}
