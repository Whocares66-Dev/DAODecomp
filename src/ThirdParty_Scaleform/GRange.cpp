// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR

#include "gfx/GRange.h"

bool (GRange::*EmitRangeIntersection())(const GRange &) const
{
    return &GRange::Intersects;
}
int (GRange::*EmitRangeComparison())(SPInt) const
{
    return &GRange::CompareTo;
}

// FUNCTION: 0x0091FAE0 GRange::Intersects

// FUNCTION: 0x0091FB10 GRange::CompareTo
