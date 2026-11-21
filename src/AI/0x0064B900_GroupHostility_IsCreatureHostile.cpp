#include "HostilityRow.h"  // verified class header (tools/adopt.py)

struct AICreature { char pad0[0x3b8]; int unk3B8; int unk3BC; unsigned int group3C0; };
class GroupHostility { public: HostilityRow* FindHostilityRow(unsigned int group); int IsCreatureHostile(void* first, void* second); };
// FUNCTION: 0x0064B900
int GroupHostility::IsCreatureHostile(void* first, void* second) {
    if (!first || !second) return 0;
    AICreature* a = (AICreature*)first;
    AICreature* b = (AICreature*)second;
    unsigned int x = a->group3C0, y = b->group3C0;
    unsigned int hi, lo;
    if (x > y) { hi = x; lo = y; } else { hi = y; lo = x; }
    if ((a->unk3B8 == 1 || b->unk3B8 == 1) && hi != lo) {
        if (!(a->unk3BC == 1 || b->unk3BC == 1)) return 0;
    } else {
        HostilityRow* row = FindHostilityRow(hi);
        if (!(row && row->IsHostileTo(lo))) return 0;
    }
    return 1;
}
