#pragma once

#include "Pathfinding/PathEnd.h"

class MovementParameters
{
  public:
    ~MovementParameters();
    MovementParameters();
    int moverId;                   // +0x0
    float radius;                  // +0x4
    float height;                  // +0x8
    int modelLodLevel;             // +0xC
    Pathfinding::PathEnd stamp;    // +0x10 position, direction and area passed to World::StampCreature
    unsigned char stamped;         // +0x40
    float stampedRadius;           // +0x44
    void *stampRecord;             // +0x48
    unsigned char stampRecordSize; // +0x4C
    unsigned char ghost;           // +0x4D
    unsigned char soft;            // +0x4E
    __forceinline float GetRadius() const
    {
        return radius;
    }
};
