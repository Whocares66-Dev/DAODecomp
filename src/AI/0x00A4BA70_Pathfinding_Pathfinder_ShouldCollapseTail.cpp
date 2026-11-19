// Candidate for 0x00A4BA70 Pathfinding::Pathfinder::ShouldCollapseTail.

namespace Pathfinding {

struct PathSearch {
    int pad0[12];
    int unk30;
    int pad1[2];
    int unk3C;
    int pad2[1];
    int unk44;
};

class Pathfinder {
public:
    int ShouldCollapseTail(void* pathSearch, void* pathSearchHolder);
};

}

// FUNCTION: 0x00A4BA70
int Pathfinding::Pathfinder::ShouldCollapseTail(void* pathSearch, void* pathSearchHolder) {
    Pathfinding::PathSearch* s = (Pathfinding::PathSearch*)pathSearch;
    int d = s->unk3C - s->unk44;
    if (d > 5 || s->unk3C == s->unk30) {
        return true;
    }
    return false;
}
