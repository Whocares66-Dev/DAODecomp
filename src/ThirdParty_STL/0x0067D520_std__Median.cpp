#include <algorithm>
#include "KDCreatureNode.h"  // verified class header (tools/adopt.py)

struct KDCompareY {
    bool operator()(KDCreatureNode* a, KDCreatureNode* b) const {
        return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(a) + 0x40) <
               *reinterpret_cast<const float*>(reinterpret_cast<const char*>(b) + 0x40);
    }
};

// FUNCTION: 0x0067D520 std::_Median<KDCreatureNode**,KDCompareY>
template void std::_Median<KDCreatureNode**, KDCompareY>(
    KDCreatureNode**, KDCreatureNode**, KDCreatureNode**, KDCompareY);
