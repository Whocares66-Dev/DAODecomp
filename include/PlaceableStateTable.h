#pragma once
#include "ECBase/ECString.h"

class PlaceableStateTable
{
  public:
    class Row
    {
      public:
        Row();
        unsigned int *animations;     // +0x0
        unsigned short actions[2][3]; // +0x4 action, result, alternate result
        int blockVis;                 // +0x10
    };
    PlaceableStateTable(const ECBase::ECString &tableName); // 0x00A3BBB0
    ~PlaceableStateTable() throw();
    unsigned int GetTransitionAnimation(unsigned short fromState, unsigned short toState);
    unsigned int GetBlockVis(int state);
    unsigned short GetAction(int state, int index);
    unsigned short GetActionResult(int state, unsigned int action, bool variation);
    ECBase::ECString name; // +0x0 (constructed by the string copy constructor
                           // 0x004C2510, 0x00A3BBE8)
    int useCount;          // +0x1C
    int stateCount;        // +0x20
    Row *rows;             // +0x24
};
