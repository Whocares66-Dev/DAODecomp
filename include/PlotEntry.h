#pragma once
// sizeof 0x18 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class PlotEntry
{
  public:
    unsigned int a0; // +0x0: resource index into PlotManager::resources (-1 if unknown)
    unsigned int a1; // +0x4: plot index within that PLO resource (-1 if unknown)
    int a2;          // +0x8: plot flag word 0 (flags 0..31)
    int a3;          // +0xC: plot flag word 1 (flags 32..63)
    int a4;          // +0x10: plot flag word 2 (flags 64..95)
    int a5;          // +0x14: plot flag word 3 (flags 96..127)
};
typedef char PlotEntry_off_a0[offsetof(PlotEntry, a0) == 0x0 ? 1 : -1];
typedef char PlotEntry_off_a1[offsetof(PlotEntry, a1) == 0x4 ? 1 : -1];
typedef char PlotEntry_off_a2[offsetof(PlotEntry, a2) == 0x8 ? 1 : -1];
typedef char PlotEntry_off_a3[offsetof(PlotEntry, a3) == 0xC ? 1 : -1];
typedef char PlotEntry_off_a4[offsetof(PlotEntry, a4) == 0x10 ? 1 : -1];
typedef char PlotEntry_off_a5[offsetof(PlotEntry, a5) == 0x14 ? 1 : -1];
typedef char PlotEntry_size[sizeof(PlotEntry) == 0x18 ? 1 : -1];
