#include <algorithm>

struct KDCreatureEntry {
    int pad[0x49];
    float y;
};
struct KDCreatureNode {
    int pad;
    KDCreatureEntry* entry;
};
struct KDCompareY {
    bool operator()(KDCreatureNode* a, KDCreatureNode* b) const {
        return a->entry->y < b->entry->y;
    }
};

// FUNCTION: 0x0067BF40 std::_Push_heap<KDCreatureNode**,int,KDCreatureNode*,KDCompareY>
template void std::_Push_heap<KDCreatureNode**, int, KDCreatureNode*, KDCompareY>(
    KDCreatureNode**, int, int, KDCreatureNode*, KDCompareY);
