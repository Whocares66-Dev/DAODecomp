#include "CRules.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"


struct Key { ECBase::ECString s; __forceinline Key(const char* x):s(x) {} __forceinline operator const ECBase::ECString&() const { return s; } };

extern CRules* g_rules;

// FUNCTION: 0x0069F030
bool __cdecl IsCombatHumanoid(int aprRow)
{
    bool found = false;
    ECBase::ECString rowText;
    if (g_rules != 0) {
        if (g_rules->GetString(2, aprRow, 0xde80b418, &rowText)) {
            bool hit;
            {
                hit = rowText.find(Key("combat_humanoid"), 0) != -1;
            }
            if (hit) {
                found = true;
            }
        }
    }
    return found;
}

