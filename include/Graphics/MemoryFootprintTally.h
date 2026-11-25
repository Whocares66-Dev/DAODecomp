#pragma once
#include "ECBase/ECSet.h"

namespace Graphics {
class MemoryFootprintTally {
public:
    void Add(unsigned int key, int bytes);
    int counts[5];
    ECBase::ECSet<unsigned int> seen;  // +0x14 own, 1 files [width from tsv]
    unsigned int flags;  // +0x24 own, 1 files
};
}
