#include <algorithm>

struct KDCreatureNode {
    int pad0[0x10];
    float y;
};

struct KDCompareY {
    bool operator()(KDCreatureNode* a, KDCreatureNode* b) const {
        return a->y < b->y;
    }
};

// FUNCTION: 0x0067D520 std::_Median<KDCreatureNode**,KDCompareY>
template void std::_Median<KDCreatureNode**, KDCompareY>(
    KDCreatureNode**, KDCreatureNode**, KDCreatureNode**, KDCompareY);
