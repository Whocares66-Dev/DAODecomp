// ECDynArray<AddInItem>::RemoveAt: erases the element at index when the index is in range (the start tested first).
#include "AddInItem.h"

template<class T> void ECBase::ECDynArray<T>::RemoveAt(unsigned int index)
{
    if (this->_Myfirst != 0 && index < this->size()) {
        this->erase(this->begin() + index, this->begin() + index + 1);
    }
}

// FUNCTION: 0x004A25B0 ECBase::ECDynArray<AddInItem>::RemoveAt
template void ECBase::ECDynArray<AddInItem>::RemoveAt(unsigned int);
