#include <algorithm>
#include "KDCreatureNode.h"  // verified class header (tools/adopt.py)

struct KDCreatureEntry {
    int pad[0x49];
    float y;
};
struct KDCompareY {
    bool operator()(KDCreatureNode* a, KDCreatureNode* b) const {
        return static_cast<KDCreatureEntry*>(a->creature)->y <
            static_cast<KDCreatureEntry*>(b->creature)->y;
    }
};

// FUNCTION: 0x0067BF40 std::_Push_heap<KDCreatureNode**,int,KDCreatureNode*,KDCompareY>
template void std::_Push_heap<KDCreatureNode**, int, KDCreatureNode*, KDCompareY>(
    KDCreatureNode**, int, int, KDCreatureNode*, KDCompareY);
