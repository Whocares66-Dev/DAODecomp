#include "GroupHostility.h"
#include "HostilityRow.h"

// FUNCTION: 0x0064B830
HostilityRow* GroupHostility::FindHostilityRow(volatile unsigned int group)
{
    if (hostility == 0 || hostility->empty()) {
        return 0;
    }
    int lo = -1;
    int hi = hostility->size() - 1;
    while (hi - lo > 1) {
        int mid = (hi + lo) / 2;
        if (group <= (*hostility)[mid]->unk0) {
            hi = mid;
        } else {
            lo = mid;
        }
    }
    HostilityRow* row = (*hostility)[hi];
    if (row != 0 && row->unk0 == group) {
        return row;
    }
    return 0;
}
