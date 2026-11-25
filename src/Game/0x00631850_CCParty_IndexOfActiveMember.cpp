#include "ECBase/ECDynArray.h"

#include "CCParty.h"


// FUNCTION: 0x00631850
int CCParty::IndexOfActiveMember(unsigned int value)
{
    return activePartyIds.IndexOf(value);
}
