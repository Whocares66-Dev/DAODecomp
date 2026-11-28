// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR-
#include <Fesl/FeslUnknown_004424B0.h>

// FUNCTION: 0x004424F0
bool Fesl::FeslUnknown_004424B0::operator<(const FeslUnknown_004424B0 &other) const
{
    if (unk10 < other.unk10)
        return true;
    return unk10 == other.unk10 && unk08 < other.unk08;
}
