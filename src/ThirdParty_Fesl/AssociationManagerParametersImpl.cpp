// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/AssociationManagerParametersImpl.h"

namespace Fesl
{
// FUNCTION: 0x00423F30
void AssociationManagerParametersImpl::FUN_00423F30(unsigned bit, bool enabled)
{
    if (bit < 0x20)
    {
        if (enabled)
            unk04 |= 1 << bit;
        else
            unk04 &= ~(1 << bit);
    }
}

// FUNCTION: 0x00423F60
bool AssociationManagerParametersImpl::FUN_00423F60(unsigned bit)
{
    return (1 << (bit & 0x1f) & unk04) != 0;
}

// FUNCTION: 0x00423F80
AssociationManagerParametersImpl *AssociationManagerParametersImpl::FUN_00423F80(unsigned bit, bool enabled)
{
    if (bit < 0x20)
    {
        unsigned mask = 1 << bit;
        if (enabled)
            unk08 |= mask;
        else
            unk08 &= ~mask;
    }
    return this;
}

// FUNCTION: 0x00423FB0
bool AssociationManagerParametersImpl::FUN_00423FB0(int bit) const
{
    return (1 << (bit & 0x1f) & unk08) != 0;
}
} // namespace Fesl
