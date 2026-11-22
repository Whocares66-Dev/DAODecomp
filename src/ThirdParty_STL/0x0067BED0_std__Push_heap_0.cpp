#include <algorithm>
#include "KDCreatureNode.h"  // verified class header (tools/adopt.py)
struct CreatureData { int pad[72]; float x; };

struct KDCompareX {
    bool operator()(KDCreatureNode* a, KDCreatureNode* b) const { return static_cast<CreatureData*>(a->creature)->x < static_cast<CreatureData*>(b->creature)->x; }
};
// FUNCTION: 0x0067BED0 std::_Push_heap
template void std::_Push_heap<KDCreatureNode**, int, KDCreatureNode*, KDCompareX>(KDCreatureNode**, int, int, KDCreatureNode*, KDCompareX);


