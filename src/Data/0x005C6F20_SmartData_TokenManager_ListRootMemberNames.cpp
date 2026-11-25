#include "SmartData/TokenManager.h"
#include "SmartData/MemberIterator.h"

// FUNCTION: 0x005C6F20
void SmartData::TokenManager::ListRootMemberNames(ECBase::ECDynArray<ECBase::ECString>& names)
{
    for (unsigned int i = 0; i < lookups.size(); ++i) {
        for (MemberIterator it(lookups[i]); it.IsValid(); it.MoveNext()) {
            ECBase::ECString* name = (ECBase::ECString*)it.GetName();
            names.push_back(*name);
        }
    }
}
