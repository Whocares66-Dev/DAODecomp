#include "ECBase/ECDynArray.h"

// FUNCTION: 0x004E9640
template<class T> void ECBase::ECDynArray<T>::RemoveValue(const T& value)
{
    this->erase(std::remove(this->begin(), this->end(), value), this->end());
}

template void ECBase::ECDynArray<void*>::RemoveValue(void* const&);
