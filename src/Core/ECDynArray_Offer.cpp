#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECDynArrayOps.h"
#include "Offer.h"

// FUNCTION: 0x00498440 ECBase::ECDynArray<Offer>::At
template const void *ECBase::ECDynArray<Offer>::At(unsigned int) const;

// FUNCTION: 0x00498490
template <> __declspec(noinline) void *ECBase::ECDynArray<Offer>::At(unsigned int index)
{
    if (index < size())
        return &(*this)[index];
    return &s_default;
}
