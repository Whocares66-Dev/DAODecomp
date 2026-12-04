// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslDateTime.h"
#include <string.h>

// Sorts dated entries first, then compares by date or by case-insensitive text.
// FUNCTION: 0x004372D0
int FUN_004372D0(const Fesl::AchievementGrant *left, const Fesl::AchievementGrant *right)
{
    Fesl::AchievementGrantBase *lhs = const_cast<Fesl::AchievementGrant *>(left);
    Fesl::AchievementGrantBase *rhs = const_cast<Fesl::AchievementGrant *>(right);
    if (lhs->HasDate() && !rhs->HasDate())
        return -1;
    if (!lhs->HasDate() && rhs->HasDate())
        return 1;
    if (lhs->HasDate() && rhs->HasDate())
    {
        if (*lhs->GetDate() < *rhs->GetDate())
            return -1;
        return !(*lhs->GetDate() == *rhs->GetDate());
    }
    return _stricmp(lhs->GetName(), rhs->GetName());
}
