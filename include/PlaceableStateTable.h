#pragma once

namespace std {
// VC8 <string>: sizeof(PlaceableStateTable) is 36, expected 40. Keep the matched layout.
struct wstring {
    int pad[7];
    wstring();
    ~wstring() throw();
};
}

class PlaceableStateTable {
public:
    class Row {
    public:
        unsigned int* animations;
        unsigned short action0;
        unsigned short result0;
        unsigned short result0Variation;
        unsigned short action1;
        unsigned short result1;
        unsigned short result1Variation;
        int blockVis;
    };
    ~PlaceableStateTable() throw();
    unsigned int GetTransitionAnimation(unsigned short fromState, unsigned short toState);
    unsigned int GetBlockVis(int state);
    unsigned short GetAction(int state, int index);
    unsigned short GetActionResult(int state, unsigned int action, unsigned int variation);
    std::wstring name;  // +0x0 own, 1 files; also: ECBase::ECString name (used, 1 files)
    int useCount;  // +0x1C own, 5 files; also: int32_t useCount (structs.csv, 1 files)
    int stateCount;  // +0x20 own, 9 files; also: int32_t stateCount (structs.csv, 1 files)
    Row* rows;  // +0x24 own, 7 files; also: PlaceableStateTable::Row* rows (structs.csv, 1 files)
};

