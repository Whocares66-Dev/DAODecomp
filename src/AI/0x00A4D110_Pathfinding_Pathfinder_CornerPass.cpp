namespace Pathfinding {

struct PathSearchData {
    char pad0[0x70];
    int range[3];
};

struct PathSearchState {
    int pad0[12];
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
};

class Pathfinder {
public:
    int CutCornersInWindow(void* state, void* path, float size, unsigned char* outMore);
    int CornerPass(void* pathSearch, void* pathSearchHolder);
};

}

static __forceinline int RangeCount(Pathfinding::PathSearchData* d)
{
    int* r = d->range;
    int first = r[1];
    if (first == 0) {
        return 0;
    }
    return (r[2] - first) / 12;
}

// FUNCTION: 0x00A4D110
int Pathfinding::Pathfinder::CornerPass(void* pathSearch, void* pathSearchHolder)
{
    Pathfinding::PathSearchState* s = (Pathfinding::PathSearchState*)pathSearch;
    Pathfinding::PathSearchData** holder = (Pathfinding::PathSearchData**)pathSearchHolder;
    int before = RangeCount(*holder);
    int more = CutCornersInWindow(pathSearch, *holder, 1.5f, (unsigned char*)&more);
    s->unk40 = s->unk40 + 1;
    s->unk30 = s->unk30 + (RangeCount(*holder) - before);
    s->unk34 = s->unk34 + (RangeCount(*holder) - before);
    if (more == 0 || 10 < s->unk40) {
        s->unk3C = s->unk3C + 5;
        int v = s->unk3C;
        if (s->unk3C >= s->unk30) {
            v = s->unk30;
        }
        s->unk3C = v;
        s->unk40 = 0;
    }
    return 3;
}
