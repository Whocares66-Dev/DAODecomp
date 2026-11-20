#include <algorithm>
struct KDCreatureNode { float x; };
struct KDCompareX {
    bool operator()(KDCreatureNode* a, KDCreatureNode* b) const { return a->x < b->x; }
};
// FUNCTION: 0x0067D470 std::_Median<KDCreatureNode**,KDCompareX>
template void std::_Median<KDCreatureNode**, KDCompareX>(KDCreatureNode**, KDCreatureNode**, KDCreatureNode**, KDCompareX);
