#include "../../include/Pathfinding/PathFollower.h"

template<> std::vector<float>::vector(size_type);
template<> std::vector<void*>::vector(size_type);
template<> void std::vector<float>::_Tidy() throw();
template<> void std::vector<void*>::_Tidy() throw();

// From src/AI/0x00A474A0_Pathfinding_PathFollower_Reset.cpp
// FUNCTION: 0x00A474A0
void Pathfinding::PathFollower::Reset()
{
    unk0 = -1;
    moverRadius = 0.0f;
    unk4 = -1;
}

// From src/AI/0x00A477F0_Pathfinding_PathFollower_PathFollower.cpp
// FUNCTION: 0x00A477F0
Pathfinding::PathFollower::~PathFollower() {}

// From src/AI/0x00A47FC0_Pathfinding_PathFollower_PathFollower.cpp
// FUNCTION: 0x00A47FC0
Pathfinding::PathFollower::PathFollower()
    : unk0(-1), unk4(-1), moverRadius(0.0f), unkC(0.0f), list14(0), list24(0)
{
}
