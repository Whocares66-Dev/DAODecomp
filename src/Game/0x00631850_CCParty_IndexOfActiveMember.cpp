#include "ECBase/ECDynArray.h"

class CCParty {
public:
    int pad0[0x234 / 4];
    ECBase::ECDynArray<unsigned int> activeMembers;
    int IndexOfActiveMember(unsigned int value);
};

// FUNCTION: 0x00631850
int CCParty::IndexOfActiveMember(unsigned int value)
{
    return activeMembers.IndexOf(value);
}
