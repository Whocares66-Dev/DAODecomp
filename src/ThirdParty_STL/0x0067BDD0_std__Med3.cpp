#include <algorithm>
struct CreatureData { int pad[72]; float x; };
struct KDCreatureNode { int pad; CreatureData* creature; };
struct KDCompareX {
    bool operator()(KDCreatureNode* a, KDCreatureNode* b) const { return a->creature->x < b->creature->x; }
};
// FUNCTION: 0x0067BDD0 std::_Med3<KDCreatureNode**,KDCompareX>
template void std::_Med3<KDCreatureNode**, KDCompareX>(KDCreatureNode**, KDCreatureNode**, KDCreatureNode**, KDCompareX);
