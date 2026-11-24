#include "ECBase/ECDynArray.h"

class CCParty {
public:
    char pad0[0x260];
    ECBase::ECDynArray<unsigned int> nonPartyFollowerIds;
    int GetActiveCount();
    int IndexOfActiveMember(unsigned int value);
    int GetFollowerSlot(unsigned int a, unsigned int b);
};

// FUNCTION: 0x00631D90
int CCParty::GetFollowerSlot(unsigned int a, unsigned int b)
{
    int iVar1 = IndexOfActiveMember(b);
    int iVar2 = IndexOfActiveMember(a);
    if (iVar2 == 0) {
        return iVar1 - 1;
    }
    if (iVar2 > 0) {
        return iVar2 - 1;
    }
    unsigned int n = GetActiveCount();
    unsigned int v = a;
    iVar2 = nonPartyFollowerIds.IndexOf(v);
    if (iVar2 >= 0) {
        return (int)(n + (unsigned int)iVar2) - 1;
    }
    return -1;
}
