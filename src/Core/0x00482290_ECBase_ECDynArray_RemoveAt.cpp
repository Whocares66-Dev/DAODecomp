// ECDynArray<OnlineRec24>::RemoveAt: erases the element at index when the index is in range (the start tested first).
#include "HttpManager.h"

template<class T> void ECBase::ECDynArray<T>::RemoveAt(unsigned int index)
{
    if (this->_Myfirst != 0 && index < this->size()) {
        this->erase(this->begin() + index, this->begin() + index + 1);
    }
}

// FUNCTION: 0x00482290 ECBase::ECDynArray<OnlineRec24>::RemoveAt
template void ECBase::ECDynArray<OnlineRec24>::RemoveAt(unsigned int);
