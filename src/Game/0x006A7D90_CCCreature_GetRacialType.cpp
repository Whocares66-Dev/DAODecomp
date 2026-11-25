class CCCreatureStats;

namespace SmartData {
    class Attribute {
    public:
        int pad0[4];
        CCCreatureStats* Get();
    };
}

class CCCreatureStats {
public:
    int GetRacialType();
};

#include "CAppearance.h"


class CCCreature {
public:
    int pad0[0x7B0 / 4];
    CAppearance* appearance;
    int pad1[(0x7C4 - 0x7B4) / 4];
    SmartData::Attribute stats;
    int GetRacialType();
};

// FUNCTION: 0x006A7D90
int CCCreature::GetRacialType()
{
    if (stats.Get() != 0)
    {
        return stats.Get()->GetRacialType();
    }
    if (appearance != 0)
    {
        return appearance->dw54;
    }
    return -1;
}
