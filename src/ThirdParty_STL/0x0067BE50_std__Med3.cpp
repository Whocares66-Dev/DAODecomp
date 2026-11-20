#include <algorithm>
struct CCreature { char pad[0x124]; float y; };
struct KDCreatureNode { int unk0; CCreature* creature; };
struct KDCompareY {
    bool operator()(KDCreatureNode* a, KDCreatureNode* b) const { return a->creature->y < b->creature->y; }
};
// FUNCTION: 0x0067BE50 std::_Med3<KDCreatureNode**,KDCompareY>
template void std::_Med3(KDCreatureNode**, KDCreatureNode**, KDCreatureNode**, KDCompareY);
