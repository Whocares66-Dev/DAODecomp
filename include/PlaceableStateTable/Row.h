#pragma once

namespace PlaceableStateTable {
class Row {
public:
    Row();
    int animations;  // +0x0 own, 7 files [type?]; also: ? texture (used, 1 files), uint32_t* animations (structs.csv, 1 files); overlapped by weaker: ? y +0x2
    unsigned short action0;  // +0x4 own, 7 files; also: ? height (used, 1 files), uint16_t action0 (structs.csv, 1 files)
    unsigned short result0;  // +0x6 own, 7 files; also: unsigned short texture, y, height, available (used, 1 files), uint16_t result0 (structs.csv, 1 files)
    unsigned short result0Variation;  // +0x8 own, 7 files; also: Entry sentinel (used, 1 files), uint16_t result0Variation (structs.csv, 1 files)
    unsigned short action1;  // +0xA own, 7 files; also: uint16_t action1 (structs.csv, 1 files)
    unsigned short result1;  // +0xC own, 7 files; also: uint16_t result1 (structs.csv, 1 files)
    unsigned short result1Variation;  // +0xE own, 7 files; also: uint16_t result1Variation (structs.csv, 1 files)
    int blockVis;  // +0x10 own, 7 files; also: int32_t blockVis (structs.csv, 1 files)
};
}
