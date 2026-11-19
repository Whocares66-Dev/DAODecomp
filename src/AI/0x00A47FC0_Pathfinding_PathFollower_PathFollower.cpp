namespace std {
template<class T>
struct vector {
    int unk0[4];
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Pathfinding {
class PathFollower {
public:
    PathFollower();
    int unk0;
    int unk4;
    float moverRadius;
    float unkC;
    int fineExpansions;
    std::vector<float> list14;
    std::vector<void*> list24;
    ~PathFollower();
};
}

// FUNCTION: 0x00A47FC0
Pathfinding::PathFollower::PathFollower()
    : unk0(-1), unk4(-1), moverRadius(0.0f), unkC(0.0f), list14(0), list24(0)
{
}
