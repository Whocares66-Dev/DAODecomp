#include <algorithm>
struct CreatureData { int pad[72]; float x; };
struct KDCreatureNode { int pad; CreatureData* creature; };
struct KDCompareX {
    bool operator()(KDCreatureNode* a, KDCreatureNode* b) const { return a->creature->x < b->creature->x; }
};
// FUNCTION: 0x0067BED0 std::_Push_heap
template void std::_Push_heap<KDCreatureNode**, int, KDCreatureNode*, KDCompareX>(KDCreatureNode**, int, int, KDCreatureNode*, KDCompareX);


