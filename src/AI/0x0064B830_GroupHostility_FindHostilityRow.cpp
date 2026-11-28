#include "GroupHostility.h"
#include "HostilityRow.h"

static __forceinline HostilityRow *&GetRow(ECBase::ECDynArray<HostilityRow *> *v, int pos)
{
    return pos < v->InlineSize() ? (*v)[pos] : ECBase::ECDynArray<HostilityRow *>::s_default;
}

// FUNCTION: 0x0064B830
HostilityRow *GroupHostility::FindHostilityRow(volatile unsigned int group)
{
    if (hostility == 0 || hostility->empty())
    {
        return 0;
    }
    int lo = -1;
    int hi = hostility->size() - 1;
    while (hi - lo > 1)
    {
        int mid = (hi + lo) / 2;
        if (group <= GetRow(hostility, mid)->unk0)
        {
            hi = mid;
        }
        else
        {
            lo = mid;
        }
    }
    HostilityRow *row = GetRow(hostility, hi);
    if (row != 0 && row->unk0 == group)
    {
        return row;
    }
    return 0;
}
