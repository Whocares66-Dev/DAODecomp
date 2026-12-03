// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_0041DD20.h"

namespace Fesl
{

// FUNCTION: 0x0041D960
bool FUN_0041D960(const FeslDate *left, const FeslDate *right)
{
    if (left->year > right->year)
        return true;
    if (left->year == right->year)
    {
        if (left->month > right->month)
            return true;
        if (left->month == right->month && left->day > right->day)
            return true;
    }
    return false;
}

// FUNCTION: 0x0041DD20
int FeslUnknown_0041DD20::FUN_0041DD20(const FeslDate *date) const
{
    if (!date)
        return 2;
    if ((flags & 1) && (date->year < lower.year ||
                        (date->year == lower.year &&
                         (date->month < lower.month || (date->month == lower.month && date->day < lower.day)))))
        return -1;
    if ((flags & 2) && FUN_0041D960(date, &upper))
        return 1;
    return 0;
}

} // namespace Fesl
