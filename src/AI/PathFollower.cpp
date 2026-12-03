#include "Pathfinding/PathFollower.h"

// From src/AI/0x00A474A0_Pathfinding_PathFollower_Reset.cpp
// FUNCTION: 0x00A474A0
void Pathfinding::PathFollower::Reset()
{
    currentNode = -1;
    moverRadius = 0.0f;
    targetNode = -1;
}

// From src/AI/0x00A477F0_Pathfinding_PathFollower_PathFollower.cpp
// FUNCTION: 0x00A477F0
Pathfinding::PathFollower::~PathFollower()
{
}

// From src/AI/0x00A47FC0_Pathfinding_PathFollower_PathFollower.cpp
// FUNCTION: 0x00A47FC0
Pathfinding::PathFollower::PathFollower()
    : currentNode(-1), targetNode(-1), moverRadius(0.0f), elapsedTime(0.0f), list14(0), list24(0)
{
}
