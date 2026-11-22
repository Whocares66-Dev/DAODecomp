#include <algorithm>
#include "KDCreatureNode.h"  // verified class header (tools/adopt.py)
struct KDCompareX {
    bool operator()(KDCreatureNode* a, KDCreatureNode* b) const { return *reinterpret_cast<const float*>(a) < *reinterpret_cast<const float*>(b); }
};
// FUNCTION: 0x0067D470 std::_Median<KDCreatureNode**,KDCompareX>
template void std::_Median<KDCreatureNode**, KDCompareX>(KDCreatureNode**, KDCreatureNode**, KDCreatureNode**, KDCompareX);
