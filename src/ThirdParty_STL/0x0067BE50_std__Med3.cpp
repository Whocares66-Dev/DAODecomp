#include <algorithm>
#include "KDCreatureNode.h"  // verified class header (tools/adopt.py)
struct CCreature { char pad[0x124]; float y; };
struct KDCompareY {
    bool operator()(KDCreatureNode* a, KDCreatureNode* b) const { return static_cast<CCreature*>(a->creature)->y < static_cast<CCreature*>(b->creature)->y; }
};
// FUNCTION: 0x0067BE50 std::_Med3<KDCreatureNode**,KDCompareY>
template void std::_Med3(KDCreatureNode**, KDCreatureNode**, KDCreatureNode**, KDCompareY);
