// Candidate for 0x00A477F0 Pathfinding::PathFollower::~PathFollower. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class T>
struct vector {
    int unk0[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Pathfinding {
class PathFollower {
public:
    int pad0[2];
    float moverRadius;
    int unkC;
    int fineExpansions;
    std::vector<void*> list14;
    std::vector<void*> list24;
    ~PathFollower();
};
}

// FUNCTION: 0x00A477F0
Pathfinding::PathFollower::~PathFollower() {}
