#include <vector>
struct OfferTag { int unk[9]; };
#include "ECBase/ECDynArray.h"

// FUNCTION: 0x0049BC70
void ECBase::ECDynArray<OfferTag>::RemoveAt(unsigned int index)
{
    if (index < size()) {
        erase(begin() + index, begin() + index + 1);
    }
}
