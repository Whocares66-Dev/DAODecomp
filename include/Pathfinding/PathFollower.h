#pragma once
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
    void Reset();
    ~PathFollower();
    PathFollower();
    int unk0;
    int unk4;
    float moverRadius;
    float unkC;
    int fineExpansions;
    std::vector<float> list14;
    std::vector<void*> list24;
};
}
