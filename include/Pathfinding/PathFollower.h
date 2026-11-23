#pragma once
#include <vector>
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
