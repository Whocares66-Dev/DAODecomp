#pragma once
// sizeof 0x18 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class PlotEntry
{
  public:
    unsigned int resourceIndex; // +0x0: resource index into PlotManager::resources (-1 if unknown)
    unsigned int plotIndex;     // +0x4: plot index within that PLO resource (-1 if unknown)
    unsigned int flags[4];      // +0x8: plot flag words 0..3 (flags 0..127)
};
