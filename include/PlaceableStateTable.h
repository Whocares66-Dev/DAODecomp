#pragma once
#include "ECBase/ECString.h"

class PlaceableStateTable
{
  public:
    class Row;
    PlaceableStateTable(const ECBase::ECString &tableName); // 0x00A3BBB0
    ~PlaceableStateTable() throw();
    unsigned int GetTransitionAnimation(unsigned short fromState, unsigned short toState);
    unsigned int GetBlockVis(int state);
    unsigned short GetAction(int state, int index);
    unsigned short GetActionResult(int state, unsigned int action, bool variation);
    ECBase::ECString name; // +0x0 (constructed by the string copy constructor
                           // 0x004C2510, 0x00A3BBE8)
    int useCount;          // +0x1C own, 5 files; also: int32_t useCount (structs.csv, 1
                           // files)
    int stateCount;        // +0x20 own, 9 files; also: int32_t stateCount (structs.csv,
                           // 1 files)
    Row *rows;             // +0x24 own, 7 files; also: PlaceableStateTable::Row* rows
                           // (structs.csv, 1 files)
};

#include "PlaceableStateTable/Row.h"
