#include "CRules.h"  // verified class header (tools/adopt.py)


extern CRules* g_rules;

class GdaTables {
public:
    static bool AnimTypeHasFlag(unsigned int animId, unsigned int mask);
};

// FUNCTION: 0x005CA610
bool GdaTables::AnimTypeHasFlag(unsigned int animId, unsigned int mask)
{
    unsigned int row = animId;
    if (animId > 0 && g_rules != 0) {
        animId = 0;
        bool ok = g_rules->GetInt(0, row, 0x12a02374, (int*)&animId);
        if (ok == 1) {
            return (animId & mask) != 0;
        }
    }
    return false;
}
