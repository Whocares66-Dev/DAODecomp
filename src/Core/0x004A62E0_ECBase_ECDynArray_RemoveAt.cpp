// ECDynArray<unsigned int>::RemoveAt: erases the element at index when the index is below the size (no separate test
// of the start, unlike the <AddInItem> copy 0x004A25B0).
#include "ECBase/ECDynArray.h"

// FUNCTION: 0x004A62E0 ECBase::ECDynArray<unsigned int>::RemoveAt
template<> void ECBase::ECDynArray<unsigned int>::RemoveAt(unsigned int index)
{
    if (index < this->size()) {
        this->erase(this->begin() + index, this->begin() + index + 1);
    }
}
