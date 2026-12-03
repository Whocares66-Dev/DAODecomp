// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <Fesl/FeslUnknown_004424B0.h>

// FUNCTION: 0x004424F0
bool Fesl::FeslUnknown_004424B0::operator<(const FeslUnknown_004424B0 &other) const
{
    if (highKey < other.highKey)
        return true;
    return highKey == other.highKey && lowKey < other.lowKey;
}
