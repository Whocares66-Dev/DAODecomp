// ECDynArray<void*>::RemoveAtSwap: moves the last element into index and drops the last, when the start is set and the
// index is in range.
#include "ECBase/ECDynArray.h"

template<class T> void ECBase::ECDynArray<T>::RemoveAtSwap(unsigned int index)
{
    if (this->_Myfirst == 0) {
        return;
    }
    if (!(index < this->size())) {
        return;
    }
    T& last = *(this->end() - 1);
    *(this->begin() + index) = last;
    this->resize(InlineSize() - 1, 0);
}

// FUNCTION: 0x0050BA70 ECBase::ECDynArray<void*>::RemoveAtSwap
template void ECBase::ECDynArray<void*>::RemoveAtSwap(unsigned int);
