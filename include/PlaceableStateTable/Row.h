#pragma once

#include "../PlaceableStateTable.h"

class PlaceableStateTable::Row
{
  public:
    Row();
    unsigned int *animations;        // +0x0
    unsigned short action0;          // +0x4
    unsigned short result0;          // +0x6
    unsigned short result0Variation; // +0x8
    unsigned short action1;          // +0xA
    unsigned short result1;          // +0xC
    unsigned short result1Variation; // +0xE
    int blockVis;                    // +0x10
};
