// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_00436F10.h"
#include "Fesl/FeslDateTime.h"
#include <string.h>

// Sorts dated entries first, then compares by date or by case-insensitive text.
// FUNCTION: 0x004372D0
int FUN_004372D0(Fesl::AchievementGrantBase *left, Fesl::AchievementGrantBase *right)
{
    if (left->HasDate() && !right->HasDate())
        return -1;
    if (!left->HasDate() && right->HasDate())
        return 1;
    if (left->HasDate() && right->HasDate())
    {
        if (*left->GetDate() < *right->GetDate())
            return -1;
        return !(*left->GetDate() == *right->GetDate());
    }
    return _stricmp(left->GetName(), right->GetName());
}
